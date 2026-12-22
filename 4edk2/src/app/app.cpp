// 42EDK II - pages and actions (see app.h)
#include "app.h"
#include "core.h"
#include "update.h"
#include "strings.h"
#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <algorithm>

using namespace ui;

namespace app {

Lang gLang = LANG_EN;
static bool gBeta = false;            // also offer prereleases (Settings)

const char *T (Str s)
{
  static const char *en[] = {
#define X(id, e, j) e,
    STRINGS(X)
#undef X
  };
  static const char *ja[] = {
#define X(id, e, j) j,
    STRINGS(X)
#undef X
  };
  return gLang == LANG_JA ? ja[s] : en[s];
}

static std::string F (const char *fmt, ...)
{
  char    b[512];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(b, sizeof(b), fmt, ap);
  va_end(ap);
  return b;
}

static Platform *P;
static Root     *gRoot;
static int       gSizeIdx = 3;          // 64 GiB, as before
static bool      gDark = true, gCircle = false;
static long long gFree = -2;
static float     gFreeAge = 99;

enum { PG_HOME, PG_FW, PG_DISKS, PG_SETTINGS, PG_LOG, PG_COUNT };

static void Rebuild ();

// ---------------------------------------------------------------- settings file

static void LoadUi ()
{
  FILE *f = fopen(P->settingsFile.c_str(), "r");
  if (!f) return;
  char l[128];
  while (fgets(l, sizeof(l), f)) {
    l[strcspn(l, "\r\n")] = 0;
    if (!strcmp(l, "lang=en")) gLang = LANG_EN;
    if (!strcmp(l, "lang=ja")) gLang = LANG_JA;
    if (!strcmp(l, "theme=light")) gDark = false;
    if (!strcmp(l, "theme=dark")) gDark = true;
    if (!strcmp(l, "confirm=circle")) gCircle = true;
    if (!strcmp(l, "confirm=cross")) gCircle = false;
    if (!strcmp(l, "updates=beta")) gBeta = true;
  }
  fclose(f);
}

static void SaveUi ()
{
  FILE *f = fopen(P->settingsFile.c_str(), "w");
  if (!f) return;
  fprintf(f, "# 42EDK II display settings\nlang=%s\ntheme=%s\nconfirm=%s\nupdates=%s\n",
          gLang == LANG_JA ? "ja" : "en", gDark ? "dark" : "light", gCircle ? "circle" : "cross", gBeta ? "beta" : "stable");
  fclose(f);
}

bool ConfirmIsCircle () { return gCircle; }

// ---------------------------------------------------------------- helpers

static std::string Gib (long long b)
{
  if (b < 0) return "?";
  if (b >= (1ll << 30)) return F("%lld GiB", b >> 30);
  if (b >= (1ll << 20)) return F("%lld MiB", b >> 20);
  return F("%lld KiB", b >> 10);
}

static bool FirmwareOk ()
{
  return core::FileSize(core::PayloadPath()) > 0;
}

static std::string VramText (int mib)
{
  return mib >= 1024 ? F("%d GiB", mib / 1024) : F("%d MiB", mib);
}

// After an action: an InfoBar with what the core logged meanwhile.
static void Report (size_t before, Str okTitle)
{
  const auto &l = core::Log();
  bool        err = false;
  std::string last;
  for (size_t i = before; i < l.size(); i++) {
    err |= l[i].err;
    last = l[i].text;
  }
  if (last.empty()) return;
  gRoot->Info(err ? 3 : 1, T(err ? S_FAILED : okTitle), last);
}

static Dialog *Busy (Str title)
{
  Dialog *d = new Dialog(T(title), "");
  d->progress = 2;
  gRoot->Push(d);
  d->openA.Snap(1);
  for (int i = 0; i < 2; i++) P->renderNow();   // both buffers show it before blocking
  return d;
}

static void RunBlocking (Str busy, Str okTitle, bool (*fn) ())
{
  size_t  before = core::Log().size();
  Dialog *d = Busy(busy);
  fn();
  gRoot->Close(d);
  gFreeAge = 99;
  Report(before, okTitle);
  Rebuild();
}

// ---------------------------------------------------------------- actions

enum Check { Automatic, Firmware, Application };
static Check checkMode = Automatic;
static core::Release release;
static ScrollView *MakeView (Stack *s);
static bool checking, downloading, appDownload, pendingApp, pendingFirmware, restartNeeded;
static bool checkSoon;                // from a widget's own callback: check on the next frame
static float promptDelay;
static int lastPercent = -5;

static void Badge()
{
  std::string label;
  if (checking) label = T(S_CHECKING);
  if (downloading) {
    int pct = core::UpdatePercent();
    label = appDownload ? "42EDK II  " : std::string(T(S_FIRMWARE)) + "  ";
    if (pct < 0) label += T(S_CANCEL_PENDING);
    else if (pct > 100) label += T(pct == 101 ? S_VERIFY : S_INSTALLING);
    else label += F("%s %d%%", T(S_DOWNLOADING), pct);
  }
  if (label != gRoot->badge) {
    gRoot->badge = label;
    gRoot->Invalidate();
  }
}

static bool BusyUpdating()
{
  if (!downloading && !checking) return false;
  gRoot->Info(0, "42EDK II", gRoot->badge);
  return true;
}

static void DoBoot ()
{
  if (BusyUpdating()) return;
  RunBlocking(S_SENDING, S_BOOT_SENT, core::BootUefi);
}
static void DoUsb () { if (!BusyUpdating()) RunBlocking(S_COPYING, S_DONE, core::UpdateFromUsb); }

static void BeginCheck(Check mode)
{
  if (downloading) return;
  if (mode == Application && restartNeeded) { gRoot->Info(0, "42EDK II", T(S_REOPEN)); return; }
  // A second press during the startup check must not suppress the other offer.
  if (checking) { BusyUpdating(); return; }
  checking = core::StartCheck(gBeta);
  if (!checking) return;
  checkMode = mode;
  Rebuild();
}

static void DoNet() { BeginCheck(Firmware); }

// One paragraph of the changelog, focusable so that the page scrolls through it.
class NoteRow : public Widget {
public:
  NoteRow (const std::string &t, int n) : text(t) { focusable = true; id = "note." + std::to_string(n); }
  float Measure (float w) override
  {
    if (w != wrapW) { Wrap(text, BODY, w - 56, lines); wrapW = w; }     // laid out every frame: wrap once
    return 32 + lines.size() * LineH(BODY);
  }
  void Draw (Canvas &c) override
  {
    float a = focusA.v;
    c.FillRound(sr.x, sr.y, sr.w, sr.h, 8, Mix(th.card, th.cardHover, a));
    c.StrokeRound(sr.x, sr.y, sr.w, sr.h, 8, 1, th.stroke);
    FocusVisual(c, sr, 8, a);
    float y = sr.y + 16;
    for (auto &l : lines) { Text(c, sr.x + 28, y, l, BODY, th.text); y += LineH(BODY); }
  }
  std::string text;
  float       wrapW = -1;
  std::vector<std::string> lines;
};

// The update screen: fills the display.  Left: what is offered, progress, the buttons.  Right: the changelog.
class UpdateView : public Overlay {
public:
  enum Phase { Ask, Working, Finished };
  explicit UpdateView (bool app) : app(app)
  {
    main = new Button(T(S_UPDATE), true);
    main->id = "update.main";
    main->onClick = [this]() { Main(); };
    later = new Button(T(S_LATER), false);
    later->id = "update.later";
    later->onClick = [this]() { Back(); };
    Stack *s = new Stack(false, 10);
    s->padTop = 6;
    s->padBottom = 24;
    int n = 0;
    const std::string &t = release.changelog;
    for (size_t at = 0; at < t.size();) {
      size_t end = std::min(t.find('\n', at), t.size());
      std::string line = t.substr(at, end - at);
      at = end + 1;
      if (line.empty()) continue;
      if (line.compare(0, 2, "# ") == 0) {
        Label *l = new Label(line.substr(2), SUBTITLE, 0, false);
        l->topPad = s->kids.empty() ? 0 : 28;
        s->Add(l);
      } else if (line.compare(0, 3, "## ") == 0) {
        Label *l = new Label(line.substr(3), STRONG, 1, false);
        l->topPad = 8;
        s->Add(l);
      } else {
        s->Add(new NoteRow(line.compare(0, 2, "- ") == 0 ? line.substr(2) : line, n++));
      }
    }
    if (!n) s->Add(new Label(T(S_NOTES_NONE), BODY, 1));
    notes = MakeView(s);
    Add(main); Add(later); Add(notes);
  }

  bool        Covers () const override { return true; }
  ScrollView *Scroller () override { return notes; }

  void Layout (float sw, float sh) override
  {
    const float m = 96, top = 72;
    left = { m, top, 640, sh - 2 * top };
    const float rx = left.x + left.w + 72;
    notes->Arrange(rx, top + LineH(TITLE) + 24, sw - m - rx, sh - 2 * top - LineH(TITLE) - 24);
    notes->Place(0, 0);
    const bool two = later->visible;
    const float bw = two ? (left.w - 16) / 2 : left.w, by = left.y + left.h - 72;
    main->Arrange(left.x, by, bw, 72);
    main->Place(0, 0);
    later->Arrange(left.x + bw + 16, by, bw, 72);
    later->Place(0, 0);
  }

  void Draw (Canvas &c) override
  {
    const float x = left.x;
    float y = left.y;
    Text(c, x, y, T(S_AVAILABLE), STRONG, th.accent);
    y += LineH(STRONG) + 12;
    Text(c, x, y, app ? "42EDK II" : T(S_FIRMWARE), DISPLAY, th.text, left.w);
    y += LineH(DISPLAY) + 20;
    std::string from = app ? "v" + P->version : release.currentFirmware;
    std::string to = app ? "v" + release.version : release.tag;
    Text(c, x, y, from.empty() ? to : from + "  →  " + to, SUBTITLE, th.text, left.w);
    y += LineH(SUBTITLE) + 8;
    Text(c, x, y, F("%s  ·  %.1f MiB", release.name.c_str(), (app ? release.package : release.firmware).size / 1048576.0),
         BODY, th.text2, left.w);
    y += LineH(BODY) + 32;

    std::string text = msg;
    if (phase == Ask) text = T(app ? S_APP_HOW : S_FW_HOW);
    if (phase == Working) {
      const int pct = core::UpdatePercent();
      text = pct < 0 ? T(S_CANCEL_PENDING) : pct == 101 ? T(S_VERIFY) : pct > 101 ? T(S_INSTALLING)
                     : F("%s  %d%%", T(S_DOWNLOADING), pct);
      ProgressBar(c, x, y, left.w, pct < 0 ? 0 : std::min(pct, 100) / 100.0f, false, Now());
      y += 32;
    }
    const float in = phase == Finished ? 56 : 0;
    if (phase == Finished) InfoIcon(c, sev, x + 20, y + LineH(BODY) / 2, 36);
    std::vector<std::string> lines;
    Wrap(text, BODY, left.w - in, lines);
    for (auto &l : lines) { Text(c, x + in, y, l, BODY, phase == Finished ? th.text : th.text2); y += LineH(BODY); }

    c.FillRect(left.x + left.w + 35, left.y, 1.5f, left.h, th.divider);
    Text(c, notes->sr.x, left.y, T(S_NOTES), TITLE, th.text);
    Widget::Draw(c);
  }

  void Back () override
  {
    if (phase == Working) return;          // the button cancels: a stray press must not
    promptDelay = 0.6f;
    gRoot->Close(this);
  }

  void Finish (int severity, const std::string &text)
  {
    phase = Finished;
    sev = severity;
    msg = text;
    main->text = T(S_CLOSE);
    main->enabled = true;
    gRoot->Focus(main);
    gRoot->Invalidate();
  }

  // installing cannot be cancelled any more
  void Progress () { main->enabled = core::UpdatePercent() >= 0 && core::UpdatePercent() < 102; gRoot->Invalidate(); }

private:
  void Main ()
  {
    if (phase == Finished) { Back(); return; }
    if (phase == Working) { core::CancelUpdate(); Progress(); return; }
    if (!core::StartUpdate(release, app)) { later->visible = false; Finish(3, T(S_UPDATE_ERR)); return; }
    appDownload = app;
    downloading = true;
    lastPercent = -5;
    phase = Working;
    main->text = T(S_CANCEL);
    later->visible = false;
    gRoot->Focus(main);
  }

  const bool  app;
  Phase       phase = Ask;
  int         sev = 1;
  std::string msg;
  Rect        left;
  Button     *main, *later;
  ScrollView *notes;
};

static UpdateView *updateView;              // valid while a download it started runs

static void Offer(bool app)
{
  updateView = new UpdateView(app);
  gRoot->Push(updateView);
  updateView->openA.Snap(1);                // no fade: that would draw two full screens per frame
}

static void UpdatePrompts(float dt)
{
  if (checkSoon) { checkSoon = false; BeginCheck(Application); }
  if (downloading) {
    if (lastPercent != core::UpdatePercent()) {
      lastPercent = core::UpdatePercent();
      updateView->Progress();
      Badge();
    }
    core::UpdateResult result;
    std::string error;
    if (!core::PollUpdate(result, error)) return;
    downloading = false;
    const bool failed = result == core::UpdateResult::Failed;
    if (result == core::UpdateResult::Saved) {
      restartNeeded = true;
      pendingFirmware = false; // recheck the active firmware after the installation
    }
    std::string msg = T(failed ? S_UPDATE_ERR : result == core::UpdateResult::Cancelled ? S_CANCELLED :
                        appDownload ? S_REOPEN : S_DONE);
    if (failed && !error.empty()) msg += "\n" + error;
    core::LogMsg(failed, "%s %s: %s", appDownload ? "42EDK II" : T(S_FIRMWARE), release.tag.c_str(), msg.c_str());
    gFreeAge = 99;
    Rebuild();
    updateView->Finish(failed ? 3 : result == core::UpdateResult::Cancelled ? 0 : 1, msg);
    return;
  }
  if (gRoot->HasOverlay()) return;
  bool ok;
  if (checking && core::PollCheck(release, ok)) {
    checking = false;
    gRoot->note = release.betaVersion.empty() ? "" : F(T(S_BETA_AVAILABLE), release.betaVersion.c_str());
    Rebuild();
    pendingFirmware = ok && checkMode != Application && release.offerFirmware;
    pendingApp = ok && checkMode != Firmware && !restartNeeded &&
                 core::VersionCode(release.version) > core::VersionCode(P->version);
    if (!ok) core::LogMsg(true, "Could not fetch or validate the release index");
    if (!pendingFirmware && !pendingApp && checkMode != Automatic)
      gRoot->Info(ok ? 1 : 3, checkMode == Application ? "42EDK II" : T(S_FIRMWARE), T(ok ? S_CURRENT : S_CHECK_ERR));
  }
  if (checking) return;
  if (promptDelay > 0) { promptDelay -= dt; return; }
  if (pendingApp) {
    pendingApp = false;
    Offer(true);
  } else if (pendingFirmware) {
    pendingFirmware = false;
    Offer(false);
  }
}

static void DoCreateRun (int gib)
{
  size_t  before = core::Log().size();
  Dialog *d = new Dialog(F(T(S_CREATING), 0), "");
  d->progress = 1;
  d->detail = T(S_CANCEL_HINT);
  gRoot->Push(d);
  d->openA.Snap(1);
  P->pollCancel();                                     // buttons held now do not cancel
  core::CreateImage(gib, [&](const core::Progress &p) {
    d->title = F(T(S_CREATING), p.number);
    d->value = p.total > 0 ? (float)((double)p.done / p.total) : 0;
    d->body  = p.flushing ? T(S_FLUSHING)
                          : F(T(S_CREATING_BODY), p.done >> 30, p.gib, p.mibPerSec, p.minutesLeft);
    if (p.flushing) d->detail.clear();
    P->renderNow();
  }, [&]() { return P->pollCancel(); });
  gRoot->Close(d);
  gFreeAge = 99;
  const auto &l = core::Log();
  bool cancelled = l.size() > before && strncmp(l.back().text.c_str(), "Cancelled", 9) == 0;
  if (cancelled) gRoot->Info(2, T(S_CANCELLED), l.back().text);
  else Report(before, S_DONE);
  Rebuild();
}

static void DoCreateAsk ()
{
  int              gib = core::kSizes[gSizeIdx];
  core::CreatePlan plan;
  size_t           before = core::Log().size();
  if (!core::CreateCheck(gib, plan)) {
    const auto &l = core::Log();
    std::string msg;
    for (size_t i = before; i < l.size(); i++) msg += (msg.empty() ? "" : "  ") + l[i].text;
    gRoot->Info(3, T(S_NOT_ENOUGH), msg);
    return;
  }
  std::string body = plan.freeBytes >= 0
                     ? F(T(S_CREATE_BODY), gib, plan.freeBytes >> 30, (plan.freeBytes >> 30) - gib)
                     : F(T(S_CREATE_UNK), gib);
  Dialog *d = new Dialog(F(T(S_CREATE_Q), plan.number), body);
  d->sev = plan.freeBytes >= 0 ? 0 : 2;
  d->AddButton(T(S_CREATE), true, [d, gib]() { gRoot->Close(d); DoCreateRun(gib); });
  Button *c = d->AddButton(T(S_CANCEL), false, [d]() { gRoot->Close(d); core::LogMsg(false, "Nothing created"); });
  d->onBack = [c]() { c->onClick(); };
  gRoot->Push(d);
}

static void DoDeleteAsk (const core::Image &im)
{
  Dialog *d = new Dialog(F(T(S_DELETE_Q), im.name.c_str()), F(T(S_DELETE_BODY), Gib(im.size).c_str()));
  d->sev = 2;
  std::string name = im.name;
  d->AddButton(T(S_DELETE), false, [d, name]() {
    gRoot->Close(d);
    size_t before = core::Log().size();
    core::DeleteImage(name);
    gFreeAge = 99;
    Report(before, S_DONE);
    Rebuild();
  });
  Button *c = d->AddButton(T(S_CANCEL), true, [d]() { gRoot->Close(d); });
  d->onBack = [c]() { c->onClick(); };
  gRoot->Push(d);
}

// ---------------------------------------------------------------- custom widgets

// The EZ-mode hero: one big card that boots, with the state at a glance.
class Hero : public Widget {
public:
  Hero () { focusable = true; fixedH = 210; id = "home.boot"; }
  void Draw (Canvas &c) override
  {
    float a = focusA.v, g = 0;   // focused items keep their size
    Rect  q = { sr.x - g, sr.y - g, sr.w + 2 * g, sr.h + 2 * g };
    if (a > 0.01f) c.Shadow(q.x, q.y + 6, q.w, q.h, 8, 22, Rgb(0x000000, (uint8_t)(110 * a * th.shadow)));   // same as the other cards
    c.FillRound(q.x, q.y, q.w, q.h, 8, Mix(th.card, th.cardHover, a));
    c.StrokeRound(q.x, q.y, q.w, q.h, 8, 1, th.stroke);
    FocusVisual(c, q, 8, a);

    Text(c, sr.x + 56, sr.y + (sr.h - LineH(DISPLAY)) / 2, T(S_BOOT_TITLE), DISPLAY, enabled ? th.text : th.textDisabled);

    // the state is in the header (free space, VRAM); only a missing firmware is said here
    bool fw = FirmwareOk();

    // the big button
    float bw = 360, bh = 96, bx = sr.x + sr.w - bw - 56, by = sr.y + (sr.h - bh) / 2;
    Col bg = enabled && fw ? Mix(th.accent, th.accentHover, a) : th.ctrl;
    Col fg = enabled && fw ? th.onAccent : th.textDisabled;
    c.FillRound(bx, by, bw, bh, 10, bg);
    std::string t = T(S_BOOT_BUTTON);
    float tw = TextW(t, TITLE) + 64;
    Icon(c, I_POWER, bx + (bw - tw) / 2 + 22, by + bh / 2, 40, fg);
    Text(c, bx + (bw - tw) / 2 + 64, by + (bh - LineH(TITLE)) / 2, t, TITLE, fg);
    if (!fw) Text(c, bx, by + bh + 12, T(S_BOOT_NOFW), CAPTION, th.text2, bw);
  }
};

// One log line (focusable so a gamepad can scroll through them).
class LogRow : public Widget {
public:
  LogRow (const core::LogLine &l, int n) : line(l) { focusable = true; fixedH = 72; id = "log." + std::to_string(n); }
  void Draw (Canvas &c) override
  {
    float a = focusA.v;
    c.FillRound(sr.x, sr.y, sr.w, sr.h, 8, Mix(th.card, th.cardHover, a));
    c.StrokeRound(sr.x, sr.y, sr.w, sr.h, 8, 1, th.stroke);
    FocusVisual(c, sr, 8, a);
    InfoIcon(c, line.err ? 3 : 1, sr.x + 40, sr.y + sr.h / 2, 28);
    Text(c, sr.x + 76, sr.y + (sr.h - LineH(BODY)) / 2, line.text, BODY, th.text, sr.w - 100);
  }
  core::LogLine line;
};

// ---------------------------------------------------------------- page builders

static Label *Section (Stack *s, Str t)
{
  Label *l = new Label(T(t), STRONG, 0, false);
  l->topPad = 22;
  s->Add(l);
  return l;
}

static Stack *PageStack (Str title)
{
  Stack *s = new Stack(false, 10);
  s->padTop = 14;                 // room for the focus ring of the first card
  s->padBottom = 24;
  (void)title;                    // no page title: the nav row above already shows where you are
  return s;
}

static ScrollView *MakeView (Stack *s)
{
  ScrollView *v = new ScrollView();
  v->Add(s);
  return v;
}

static ScrollView *BuildHome ()
{
  Stack *s = PageStack(S_COUNT);
  Hero  *h = new Hero();
  h->enabled = !checking && !downloading;
  h->onClick = DoBoot;
  h->hintOk = T(S_BOOT_BUTTON);
  s->Add(h);

  Section(s, S_QUICK);
  Stack *row = new Stack(true, 24);
  row->padTop = 6;
  Tile *t1 = new Tile(I_USB, T(S_USB_TITLE), T(S_USB_SHORT));
  t1->id = "home.usb"; t1->enabled = !checking && !downloading;
  t1->onClick = DoUsb; t1->hintOk = T(S_UPDATE);
  Tile *t2 = new Tile(I_CLOUD, T(S_NET_TITLE), T(S_NET_SHORT));
  t2->id = "home.net"; t2->onClick = DoNet; t2->hintOk = T(downloading && !appDownload ? S_CANCEL : S_CHECK);
  Tile *t3 = new Tile(I_DISK, T(S_CREATE_TILE), T(S_CREATE_SHORT));
  t3->id = "home.create";
  t3->onClick = []() { gRoot->SelectPage(PG_DISKS, false); gRoot->FocusId("disks.create"); };
  t3->hintOk = T(S_OPEN);
  row->Add(t1); row->Add(t2); row->Add(t3);
  s->Add(row);

  Section(s, S_STATUS);
  bool fw = FirmwareOk();
  Card *c1 = new Card(I_CHIP, T(S_FIRMWARE), core::kBootDir, new ValueText(T(fw ? S_FW_OK : S_FW_MISSING), fw ? 4 : 1, fw ? I_CHECK : I_WARN));
  c1->id = "home.fw"; c1->chevron = true; c1->hintOk = T(S_VIEW);
  c1->onClick = []() { gRoot->SelectPage(PG_FW, true); };
  int nimg = (int)core::ScanImages().size();
  Card *c2 = new Card(I_DISK, T(S_IMAGES), core::kImgDir, new ValueText(F(T(S_IMAGES_N), nimg)));
  c2->id = "home.disks"; c2->chevron = true; c2->hintOk = T(S_VIEW);
  c2->onClick = []() { gRoot->SelectPage(PG_DISKS, true); };
  Card *c3 = new Card(I_CHIP, T(S_VRAM), core::kVramFile, new ValueText(VramText(core::VramMiB())));
  c3->id = "home.vram"; c3->chevron = true; c3->hintOk = T(S_VIEW);
  c3->onClick = []() { gRoot->SelectPage(PG_SETTINGS, false); gRoot->FocusId("set.vram"); };
  s->Add(c1); s->Add(c2); s->Add(c3);
  return MakeView(s);
}

static ScrollView *BuildFirmware ()
{
  Stack *s = PageStack(S_FIRMWARE);
  Section(s, S_INSTALLED);
  for (int i = 0; i < core::NFILES; i++) {
    char p[256];
    snprintf(p, sizeof(p), "%s/%s", core::kBootDir, core::kFiles[i]);
    const char *path = i == 0 ? core::PayloadPath() : p;
    long long sz = core::FileSize(path);
    std::string title = core::kFiles[i];
    if (sz > 0) title += "   ·   " + core::FileVersion(path, i);
    Card *c = new Card(I_FILE, title, path,
                       new ValueText(sz > 0 ? F("%lld KiB", sz >> 10) : T(S_MISSING), sz > 0 ? 4 : 2, sz > 0 ? I_CHECK : I_NONE));
    c->id = F("fw.file%d", i);
    s->Add(c);
  }
  Section(s, S_UPDATE);
  Card *u = new Card(I_USB, T(S_USB_TITLE), T(S_USB_DESC), new MiniButton(T(S_INSTALL), true));
  u->id = "fw.usb"; u->enabled = !checking && !downloading;
  u->onClick = DoUsb; u->hintOk = T(S_INSTALL);
  Card *n = new Card(I_CLOUD, T(S_NET_TITLE), "", new MiniButton(T(downloading && !appDownload ? S_CANCEL : S_CHECK), false));
  n->id = "fw.net"; n->onClick = DoNet; n->hintOk = T(downloading && !appDownload ? S_CANCEL : S_CHECK);
  s->Add(u); s->Add(n);
  return MakeView(s);
}

static ScrollView *BuildDisks ()
{
  Stack *s = PageStack(S_DISKS);
  Section(s, S_NEW_DISK);
  std::vector<std::string> sizes;
  for (int v : core::kSizes) sizes.push_back(F("%d GiB", v));
  Combo *cb = new Combo(sizes, gSizeIdx, [](int i) { gSizeIdx = i; Rebuild(); });
  cb->openHint = T(S_OPEN); cb->changeHint = T(S_CHANGE);
  Card *sz = new Card(I_DISK, T(S_SIZE), F(T(S_SIZE_DESC), (int)core::KEEP_FREE_GIB), cb);
  sz->id = "disks.size";
  s->Add(sz);

  auto imgs = core::ScanImages();
  std::sort(imgs.begin(), imgs.end(), [](const core::Image &a, const core::Image &b) {
    return a.name.size() != b.name.size() ? a.name.size() < b.name.size() : a.name < b.name;
  });
  int  next = 0;
  for (; next < 100; next++) {
    bool used = false;
    for (auto &im : imgs) used |= (im.name == F("disk%d.img", next));
    if (!used) break;
  }
  std::string desc = F(T(S_CREATE_DESC), next) + "  ·  " +
                     (gFree >= 0 ? F(T(S_FREE), Gib(gFree).c_str()) : std::string(T(S_FREE_UNKNOWN)));
  Card *cr = new Card(I_ADD, F("%s  (%d GiB)", T(S_CREATE), core::kSizes[gSizeIdx]), desc, new MiniButton(T(S_CREATE), true, I_ADD));
  cr->id = "disks.create"; cr->onClick = DoCreateAsk; cr->hintOk = T(S_CREATE);
  s->Add(cr);

  Section(s, S_IMAGES);
  if (imgs.empty()) s->Add(new Label(T(S_NO_IMAGES), BODY, 1));
  for (auto &im : imgs) {
    Card *c = new Card(I_DISK, im.name, F("%s/%s", core::kImgDir, im.name.c_str()),
                       new ValueText(Gib(im.size), 1));
    c->id = "disks.img." + im.name;
    core::Image copy = im;
    c->onClick = [copy]() { DoDeleteAsk(copy); };
    c->onX = c->onClick;                                // Delete key / Square
    c->hintOk = T(S_DELETE);
    s->Add(c);
  }
  return MakeView(s);
}

static ScrollView *BuildSettings ()
{
  Stack *s = PageStack(S_SETTINGS);
  Section(s, S_BOOT_SECTION);
  std::vector<std::string> vo;
  int vsel = 0, cur = core::VramMiB();
  for (int i = 0; i < 4; i++) {
    int v = core::kVram[i];
    // the default is "automatic", as in the firmware's Setup (gpu.vram=auto): no vram.txt, the loader takes 256 MiB
    vo.push_back(v == core::VRAM_DEFAULT ? F(gLang == LANG_JA ? "自動（%s）" : "Auto (%s)", VramText(v).c_str()) : VramText(v));
    if (v == cur) vsel = i;
  }
  Combo *vc = new Combo(vo, vsel, [](int i) {
    size_t before = core::Log().size();
    core::SetVramMiB(core::kVram[i]);
    Report(before, S_DONE);
    Rebuild();
  });
  vc->openHint = T(S_OPEN); vc->changeHint = T(S_CHANGE);
  std::string vd = T(S_VRAM_DESC);
  std::string usb = core::VramUsbOverride();
  if (!usb.empty()) vd += "  " + F(T(S_VRAM_USB), usb.c_str());
  Card *v = new Card(I_CHIP, T(S_VRAM), vd, vc);
  v->id = "set.vram";
  s->Add(v);

  Toggle *et = new Toggle(core::EarlyDisplayOn(), [](bool on) {
    size_t before = core::Log().size();
    core::SetEarlyDisplay(on);
    Report(before, S_DONE);
  });
  Card *e = new Card(I_POWER, T(S_EARLYCON), T(S_EARLYCON_DESC), et);
  e->id = "set.earlycon";
  s->Add(e);

  Section(s, S_DISPLAY);
  Combo *lc = new Combo({ "日本語", "English" }, gLang == LANG_JA ? 0 : 1, [](int i) {
    gLang = i == 0 ? LANG_JA : LANG_EN;
    SaveUi();
    Rebuild();
  });
  lc->openHint = T(S_OPEN); lc->changeHint = T(S_CHANGE);
  Card *l = new Card(I_GLOBE, T(S_LANGUAGE), "", lc);
  l->id = "set.lang";
  Combo *tc = new Combo({ T(S_DARK), T(S_LIGHT) }, gDark ? 0 : 1, [](int i) {
    gDark = i == 0;
    ApplyTheme(gDark);
    SaveUi();
  });
  tc->openHint = T(S_OPEN); tc->changeHint = T(S_CHANGE);
  Card *t = new Card(I_THEME, T(S_THEME), "", tc);
  t->id = "set.theme";
  Combo *kc = new Combo({ T(S_CROSS), T(S_CIRCLE) }, gCircle ? 1 : 0, [](int i) {
    gCircle = i == 1;
    ui::confirmCircle = gCircle;
    SaveUi();
  });
  kc->openHint = T(S_OPEN); kc->changeHint = T(S_CHANGE);
  Card *k = new Card(I_GAMEPAD, T(S_CONFIRM), "", kc);
  k->id = "set.confirm";
  s->Add(l); s->Add(t); s->Add(k);

  Section(s, S_ABOUT);
  Card *a = new Card(I_INFO, "42EDK II", T(S_VERSION) + std::string(" ") + P->version, new MiniButton(T(downloading && appDownload ? S_CANCEL : S_CHECK), false));
  a->id = "set.about"; a->focusable = true;
  Card *b = new Card(I_CLOUD, T(S_BETA), T(S_BETA_DESC), new Toggle(gBeta, [](bool on) {
    gBeta = on;
    SaveUi();
    if (on) checkSoon = true;
  }));
  b->id = "set.beta";
  Card *p = new Card(I_FOLDER, T(S_PATHS), T(S_PATHS_DESC));
  p->id = "set.paths"; p->focusable = true;
  Card *in = new Card(I_GAMEPAD, T(S_INPUT), P->inputStatus ? P->inputStatus() : "");
  in->id = "set.input"; in->focusable = true;
  a->onClick = []() { BeginCheck(Application); };
  a->hintOk = T(downloading && appDownload ? S_CANCEL : S_CHECK);
  s->Add(a); s->Add(b); s->Add(p); s->Add(in);
  return MakeView(s);
}

static ScrollView *BuildLog ()
{
  Stack *s = PageStack(S_ACTIVITY);
  s->Add(new Label(T(S_LOG_DESC), CAPTION, 1));
  const auto &l = core::Log();
  if (l.empty()) s->Add(new Label(T(S_NO_LOG), BODY, 1));
  int shown = 0;
  for (int i = (int)l.size() - 1; i >= 0 && shown < 100; i--, shown++) s->Add(new LogRow(l[i], i));
  return MakeView(s);
}

static void Header ()
{
  gRoot->title = "42EDK II";
  Badge();
  gRoot->status.clear();
  gRoot->status.push_back(gFree >= 0 ? F(T(S_FREE), Gib(gFree).c_str()) : T(S_FREE_UNKNOWN));
  gRoot->status.push_back("VRAM " + VramText(core::VramMiB()));
  gRoot->status.push_back("v" + P->version);
  gRoot->hintBack    = T(S_BACK);
  gRoot->hintSection = T(S_SECTION);
  gRoot->hintClose   = T(S_CLOSE);
  gRoot->footerLeft  = core::kLogFile;
  static const Str  names[PG_COUNT] = { S_HOME, S_FIRMWARE, S_DISKS, S_SETTINGS, S_ACTIVITY };
  for (int i = 0; i < PG_COUNT && i < (int)gRoot->pages.size(); i++) gRoot->pages[i].name = T(names[i]);
}

static void Rebuild ()
{
  Header();
  gRoot->ReplacePage(PG_HOME, BuildHome());
  gRoot->ReplacePage(PG_FW, BuildFirmware());
  gRoot->ReplacePage(PG_DISKS, BuildDisks());
  gRoot->ReplacePage(PG_SETTINGS, BuildSettings());
  gRoot->ReplacePage(PG_LOG, BuildLog());
}

void Init (Platform *p)
{
  P = p;
  LoadUi();
  ApplyTheme(gDark);
  ui::confirmCircle = gCircle;
  gRoot = new Root();
  core::Init();
  gFree = core::FreeBytes();
  gFreeAge = 0;
  std::vector<Page> pages = {
    { "home", "", I_HOME, nullptr, "" },     { "fw", "", I_CHIP, nullptr, "" },
    { "disks", "", I_DISK, nullptr, "" },    { "settings", "", I_GEAR, nullptr, "" },
    { "log", "", I_LOG, nullptr, "" },
  };
  gRoot->SetPages(pages);
  Rebuild();
  gRoot->SelectPage(PG_HOME, true);
  BeginCheck(Automatic);
}

bool Frame (const Input &in, float dt)
{
  static size_t logSeen;
  bool redraw = false;
  gFreeAge += dt;
  if (gFreeAge > 2.0f && !gRoot->HasOverlay()) {       // refresh every ~2 s, as before
    gFreeAge = 0;
    long long f = core::FreeBytes();
    if ((f >> 30) != (gFree >> 30)) {
      gFree = f;
      Rebuild();
      redraw = true;
    }
  }
  static std::string inputSeen;
  static float       inputAge;
  inputAge += dt;
  if (P->inputStatus && inputAge > 0.5f && !gRoot->HasOverlay()) {   // the input card follows the device in use
    inputAge = 0;
    std::string s = P->inputStatus();
    if (s != inputSeen) {
      if (!inputSeen.empty()) { gRoot->ReplacePage(PG_SETTINGS, BuildSettings()); redraw = true; }
      inputSeen = s;
    }
  }
  if (core::Log().size() != logSeen && !gRoot->HasOverlay()) {
    logSeen = core::Log().size();
    gRoot->ReplacePage(PG_LOG, BuildLog());
  }
  bool changed = gRoot->Update(in, dt);
  UpdatePrompts(dt);
  return changed || redraw;
}

void Render (Canvas &c) { gRoot->Render(c); }

}  // namespace app
