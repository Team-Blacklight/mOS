# mOS contributor instructions

Instructions for every AI assistant working in this repository. ChatGPT reads this file directly. Claude reads it through `CLAUDE.md`, so edit this file and leave that one alone.

Read [ARCHITECTURE.md](ARCHITECTURE.md) and [docs/MISSION_LINK_PORT.md](docs/MISSION_LINK_PORT.md) first.

## Working together

- The maintainer decides what gets built, and is the only one who merges.
- Claude and ChatGPT cannot see each other's chats, and both commit through the maintainer's GitHub account. Say which assistant did the work in every pull request.
- Before you start, read the latest version of this file and look through the open pull requests. An open pull request means its files are taken, apart from this file.
- Stay in your own area below. If a task needs a file from the other area, ask the maintainer first, or leave that part as a note in your pull request.
- Work on a branch named `claude/<topic>` or `chatgpt/<topic>`, and open a draft pull request early so the other assistant can see what you are changing.
- Keep each pull request to one task. Never force-push, rebase or tidy up the other assistant's branch.
- When you finish a task, update its row in this file in the same pull request.
- Never commit passwords, keys, tokens or personal data.
- Only say something works if you ran it. If you could not test it, say so.

## Handing work over

Put this in the pull request description:

- **Done by:** Claude or ChatGPT
- **What changed:** and which files
- **Checked:** the exact commands you ran and their results
- **Not checked:** anything you could not test
- **Next:** one concrete step, and who it is for

## Checks

```bash
sh tests/run_host_tests.sh
pio test -e native
pio run -e xiao_esp32s3
idf.py set-target esp32s3 && idf.py build
```

On 2026-12-27 the first command failed on `main` in `mos_screen_timeout_test`. Pull requests 11 and 13 both carry the fix. If you cannot run PlatformIO or ESP-IDF, let GitHub's checks do it and say so.

## Rules for this repository

- **RF safety (inherited from Mission-Link):** `ML_RF_ENABLED` stays `0`. Do not enable transmission on assumptions about pinout, antenna, RF switch, frequency, or Canadian (ISED) rules. The messaging service additionally refuses to hand plaintext to the radio until an encryption layer exists (`MessagingService::Config::encryptionReady`).
- Do not claim range, encryption, delivery guarantees, or hardware compatibility without evidence. Report source review, native tests, ESP32 compile, and real-hardware tests separately.
- `lib/missionlink/` is vendored from Mission-Link (see `lib/missionlink/UPSTREAM_COMMIT`). Change protocol behaviour upstream first, then re-sync; do not fork the wire format silently.
- Display and touch hardware are not chosen yet; keep OS and app UI code on the `Canvas` / gesture abstractions so it stays testable on the host. Apps must reach the radio, clock and notifications only through `SystemContext`, never hardware directly.
- Never commit secrets or private device identifiers.
- Do not edit `README.md`. `aiagents.txt` says so.

## Who owns what

| Area | Owner |
| --- | --- |
| `components/mos_shell/`, `components/mos_apps/`, `components/mos_ui/`, `lib/mos_core/`, `lib/mos_app_*/`, `src/`, `main/`, `platformio.ini` | Claude |
| `components/mission_link/`, `desktop/`, storage and lock screen work, `docs/` for those parts | ChatGPT |
| `lib/missionlink/` | Nobody edits it here; change Mission-Link first and copy it over |
| Tests | Whoever owns the code being tested |

The storage and lock screen files in `lib/mos_core/` (`mos_storage*`, `mos_auth*`) belong to ChatGPT.

## Tasks

"Ready" means the assistant can start. "Needs the maintainer" means wait for a decision first. Pull request states are as of 2026-12-27, so check them on GitHub.

| Task | Owner | Status |
| --- | --- | --- |
| Pull request 13: watch shell with Messages, Settings and App Store | Claude | Waiting to be merged |
| Pull request 11: fixes for the failing checks | Claude | Already included in 13, so close it once 13 merges |
| Pull request 12: safe memory card eject and desktop link | ChatGPT | Update it after 13 merges, because both change `platformio.ini`, `src/main.cpp` and `mos_console.cpp` |
| Bring the retry limits from `claude/retry-hardening` up to date and open a pull request | ChatGPT | Ready after 13 merges; start a new `chatgpt/` branch |
| Choose one long-term build, ESP-IDF (`components/`) or PlatformIO (`lib/`, `src/`) | The maintainer | Undecided; do not delete either |
| Display, touch and launcher on the real screen | Claude | Needs the maintainer to confirm the parts |
| Saving messages and retry state to storage | ChatGPT | Ready after the build is chosen |
| Pairing and encryption design, shared with Mission-Link | ChatGPT | Follows Mission-Link pull request 33 |
| Built-in Card Stuff Yes app | Claude for screens, ChatGPT for pairing | Later, see `docs/roadmap.md` |
