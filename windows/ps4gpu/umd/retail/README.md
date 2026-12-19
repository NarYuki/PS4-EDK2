# Liverpool CP microcode compatibility (shared fix)

`ps4patch.py <mesa tree>...` changes one shared file, `src/amd/common/ac_cmdbuf_cp.c`, which radv
(Vulkan, hosted D3D), radeonsi (D3D10/11) and the GL driver all use. It works with both the kit CP
microcode and the one the console's firmware loads (PS4F table, "retail"). Found by disassembling
both with fail0verflow's f32dis (radeon-tools/f32):

| Packet | Retail microcode | Change on GFX7 |
|---|---|---|
| SET_PREDICATION | only the ZPASS (occlusion) operation; BOOL64/BOOL32/PRIMCOUNT spin forever waiting for occlusion results | those operations become CLEAR: draws run unconditionally; ZPASS is kept |
| SURFACE_SYNC | with any DEST_BASE bit (0x287fc3) in CP_COHER_CNTL the ME issues CS/PS/VS partial flushes and waits for each (stall, deadlock with the PFP) | CACHE_FLUSH_AND_INV_EVENT first when CB/DB actions are asked for, then SURFACE_SYNC without the DEST_BASE bits |

The script also undoes the earlier per-driver workarounds (no predication at all; SURFACE_SYNC run
by the ME, about 1.4x slower). The development build is unchanged in behaviour.

After installing a rebuilt hosted radv (`amdgpu_wddm_radv_d3d11.dll` / `...32.dll`), write its SHA-256 at
offset 100 of `amdgpu_wddm_d3d11.config` / `amdgpu_wddm_d3d1132.config`: the D3D11 UMD refuses to load it
otherwise (HRESULT 0x80070017), and Chrome falls back to CPU rendering.
The microcode file headers also need the kit version numbers (PFP 229, ME 187, CE 122, MEC 421, SDMA 76).

## Indirect draws

The retail PFP only has the old 6-dword `DRAW_(INDEX_)INDIRECT_MULTI` (no count buffer, no draw-index
register); Mesa sends the 9-dword form, which the retail PFP misparses and the ring hangs. Single
`DRAW_(INDEX_)INDIRECT` is identical on both microcodes, so `ps4patch.py` makes radv emit one
`DRAW_(INDEX_)INDIRECT` per draw on GFX7 (with `SET_SH_REG` for the draw id), turns radeonsi's
`has_draw_indirect_multi` off for GFX7, and stops advertising `drawIndirectCount` /
`VK_KHR_draw_indirect_count` / `VK_AMD_draw_indirect_count` on GFX7.

## Pipeline statistics

On `PIPELINESTAT_START` / `PIPELINESTAT_STOP` the kit ME also sets `COMPUTE_PIPELINESTAT_ENABLE`
(0xB828) to 1 / 0; the retail ME does not, so compute-shader invocation counts stay 0. `ps4patch.py`
writes the register from `ac_emit_barrier` on GFX7 (shared by radv and radeonsi).

## Audit of the other differing handlers

Equivalent for Mesa's use: `WAIT_REG_MEM` (the retail ME shares it with `COND_WRITE`; only the
unused operation 2 differs), `WRITE_DATA`, `COPY_DATA`, `CP_DMA`, `DMA_DATA`, single
`DRAW_(INDEX_)INDIRECT`, `INDEX_TYPE` (Mesa uses only 16/32-bit on GFX7), `CONTEXT_CONTROL`,
`SET_CONTEXT_REG`, `CLEAR_STATE`. `INDIRECT_BUFFER` does the CE/DE sync at every nesting level
on retail (the kit only at the top), which the single-IB1 WDDM submission does not reach.
`STRMOUT_BUFFER_UPDATE` lacks the kit's dword-offset bit, which Mesa does not set.
