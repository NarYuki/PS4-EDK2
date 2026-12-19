# PS4 Liverpool: one shared fix in src/amd/common/ac_cmdbuf_cp.c, used by radv, radeonsi and the GL driver.
# Also undoes the earlier per-driver workarounds (predpatch.py, syncpatch.py).
import sys, os
def rep(s, old, new, path, need=True):
    if old in s: return s.replace(old, new)
    if need: raise SystemExit(f'{path}: pattern not found: {old[:60]!r}')
    return s
for root in sys.argv[1:]:
    # undo earlier workarounds
    for rel, old, new in [
        ('src/amd/vulkan/radv_cmd_buffer.c',
         """   /* Liverpool (PS4): the CP microcode of retail consoles stalls the PFP on SET_PREDICATION, whatever
    * the operation (BOOL64, BOOL32, ZPASS all hang). Render unconditionally instead. */
   if (pdev->info.gfx_level == GFX7)
      return;
""", ''),
        ('src/gallium/drivers/radeonsi/si_query.c',
         """   /* Liverpool (PS4): retail CP microcode stalls the PFP on SET_PREDICATION: render unconditionally. */
   if (ctx->gfx_level == GFX7)
      return;
""", ''),
        ('src/amd/common/ac_cmdbuf_cp.c',
         """      /* Liverpool (PS4): the retail CP microcode stalls the PFP on a SURFACE_SYNC it executes itself,
       * so let the ME execute it on GFX7 too. */
      gcr_cntl |= 1u << 31; /* don't sync pfp, i.e. execute the sync in ME */""",
         """      if (gfx_level != GFX7)
         gcr_cntl |= 1u << 31; /* don't sync pfp, i.e. execute the sync in ME */""")]:
        p = os.path.join(root, rel)
        if os.path.exists(p):
            s = open(p).read(); s2 = s.replace(old, new)
            if s2 != s: open(p, 'w').write(s2); print('reverted', p)
    p = os.path.join(root, 'src/amd/common/ac_cmdbuf_cp.c'); s = open(p).read()
    if 'Liverpool (PS4) predication' in s: print('already', p); continue
    s = rep(s, """   ac_cmdbuf_begin(cs);
   if (gfx_level >= GFX9) {
      ac_cmdbuf_emit(PKT3(PKT3_SET_PREDICATION, 2, 0));""",
"""   /* Liverpool (PS4) predication: the CP microcode of retail consoles only implements the ZPASS
    * (occlusion) operation; BOOL64/BOOL32/PRIMCOUNT make the PFP wait forever for occlusion results.
    * Turn those into CLEAR: the draws run unconditionally, which is a valid result. */
   if (gfx_level == GFX7 && ((op >> 16) & 0x7) >= 2)
      op &= ~(0x7u << 16);

   ac_cmdbuf_begin(cs);
   if (gfx_level >= GFX9) {
      ac_cmdbuf_emit(PKT3(PKT3_SET_PREDICATION, 2, 0));""", p)
    s = rep(s, """      const bool is_mec = gfx_level >= GFX7 && ip_type == AMD_IP_COMPUTE;
""", """      const bool is_mec = gfx_level >= GFX7 && ip_type == AMD_IP_COMPUTE;

      /* Liverpool (PS4): with any DEST_BASE enable bit in CP_COHER_CNTL, the ME of the retail CP
       * microcode issues CS/PS/VS partial flushes inside SURFACE_SYNC and waits for each, which stalls
       * the pipeline (and can deadlock against the PFP). Flush and invalidate the CB/DB caches with
       * an event first, and send SURFACE_SYNC without the DEST_BASE bits: the same result on both
       * kit and retail microcode. */
      if (gfx_level == GFX7 && !is_mec && (gcr_cntl & 0x287fc3)) {
         if (gcr_cntl & ((1u << 25) | (1u << 26))) { /* CB_ACTION_ENA | DB_ACTION_ENA */
            ac_cmdbuf_begin(cs);
            ac_cmdbuf_emit(PKT3(PKT3_EVENT_WRITE, 0, 0));
            ac_cmdbuf_emit(0x16); /* CACHE_FLUSH_AND_INV_EVENT, EVENT_INDEX 0 */
            ac_cmdbuf_end();
         }
         gcr_cntl &= ~0x287fc3u;
         if (!(gcr_cntl & 0x7fffffff))
            gcr_cntl |= 1u << 23; /* TC_ACTION_ENA: keep the packet meaningful */
      }
""", p)
    open(p, 'w').write(s); print('patched', p)

# --- indirect draws: the retail PFP only knows the old 6-dword DRAW_(INDEX_)INDIRECT_MULTI (no count
# buffer, no draw index); Mesa sends the 9-dword one, which the retail PFP misparses (the flags dword is
# taken as the draw count and the stream desyncs). Single DRAW_(INDEX_)INDIRECT packets are the same on
# both microcodes: emit one per draw on GFX7, and stop advertising indirect draw counts.
RADV_OLD = """   radeon_begin(cs);

   if (!use_multi) {
      radeon_emit(PKT3(indexed ? PKT3_DRAW_INDEX_INDIRECT : PKT3_DRAW_INDIRECT, 3, predicating));"""
RADV_NEW = """   if (radv_device_physical(device)->info.gfx_level == GFX7 && use_multi) {
      /* Liverpool (PS4) indirect draws: one DRAW_(INDEX_)INDIRECT per draw, see ps4patch.py. */
      radeon_check_space(device->ws, cs->b, draw_count * 8);
      radeon_begin(cs);
      for (uint32_t i = 0; i < draw_count; i++) {
         if (draw_id_enable) {
            radeon_emit(PKT3(PKT3_SET_SH_REG, 1, 0));
            radeon_emit(draw_id_reg);
            radeon_emit(i);
         }
         radeon_emit(PKT3(indexed ? PKT3_DRAW_INDEX_INDIRECT : PKT3_DRAW_INDIRECT, 3, predicating));
         radeon_emit(i * stride);
         radeon_emit(vertex_offset_reg);
         radeon_emit(start_instance_reg);
         radeon_emit(di_src_sel);
      }
      radeon_end();
      cmd_buffer->state.uses_draw_indirect = true;
      return;
   }

""" + RADV_OLD
SI_OLD = """      (sscreen->info.gfx_level == GFX7 && sscreen->info.pfp_fw_version >= 211 &&
       sscreen->info.me_fw_version >= 173) ||"""
SI_NEW = """      /* Liverpool (PS4): no DRAW_INDIRECT_MULTI on GFX7, see ps4patch.py */"""
FEAT = [(".KHR_draw_indirect_count = true,", ".KHR_draw_indirect_count = pdev->info.gfx_level != GFX7, /* Liverpool (PS4) */"),
        (".AMD_draw_indirect_count = true,", ".AMD_draw_indirect_count = pdev->info.gfx_level != GFX7, /* Liverpool (PS4) */"),
        (".drawIndirectCount = true,", ".drawIndirectCount = pdev->info.gfx_level != GFX7, /* Liverpool (PS4) */")]
for root in sys.argv[1:]:
    for rel, pairs in [('src/amd/vulkan/radv_cmd_buffer.c', [(RADV_OLD, RADV_NEW)]),
                       ('src/amd/vulkan/radv_physical_device.c', FEAT),
                       ('src/gallium/drivers/radeonsi/gfx/si_gfx_screen.c', [(SI_OLD, SI_NEW)])]:
        p = os.path.join(root, rel)
        if not os.path.exists(p): continue
        s = open(p).read()
        if 'Liverpool (PS4) indirect draws' in s or 'no DRAW_INDIRECT_MULTI on GFX7' in s or 'gfx_level != GFX7, /* Liverpool' in s:
            print('already', p); continue
        for old, new in pairs:
            if s.count(old) != 1: raise SystemExit(f'{p}: {s.count(old)} matches for {old[:50]!r}')
            s = s.replace(old, new)
        open(p, 'w').write(s); print('patched', p)

# --- pipeline statistics: on PIPELINESTAT_START/STOP the kit ME also writes COMPUTE_PIPELINESTAT_ENABLE
# (0xB828 = 1/0); the retail ME does not, so compute-shader invocation counts stayed 0. Write it ourselves.
BAR_PAIRS = [("""      if (!is_mec) {
         ac_cmdbuf_event_write(V_028A90_PIPELINESTAT_START);
      } else {""", """      if (!is_mec) {
         ac_cmdbuf_event_write(V_028A90_PIPELINESTAT_START);
         if (gfx_level == GFX7) /* Liverpool (PS4) pipelinestat */
            ac_cmdbuf_set_sh_reg(R_00B828_COMPUTE_PIPELINESTAT_ENABLE, S_00B828_PIPELINESTAT_ENABLE(1));
      } else {"""),
             ("""      if (!is_mec) {
         ac_cmdbuf_event_write(V_028A90_PIPELINESTAT_STOP);
      } else {""", """      if (!is_mec) {
         ac_cmdbuf_event_write(V_028A90_PIPELINESTAT_STOP);
         if (gfx_level == GFX7) /* Liverpool (PS4) pipelinestat */
            ac_cmdbuf_set_sh_reg(R_00B828_COMPUTE_PIPELINESTAT_ENABLE, S_00B828_PIPELINESTAT_ENABLE(0));
      } else {""")]
for root in sys.argv[1:]:
    p = os.path.join(root, 'src/amd/common/ac_barrier.c')
    if not os.path.exists(p): continue
    s = open(p).read()
    if 'Liverpool (PS4) pipelinestat' in s: print('already', p); continue
    for old, new in BAR_PAIRS:
        if s.count(old) != 1: raise SystemExit(f'{p}: {s.count(old)} matches')
        s = s.replace(old, new)
    open(p, 'w').write(s); print('patched', p)
