# LibreCelik — Changelog

This file tracks user-visible and contributor-visible changes per
release. The canonical release notes live on GitHub Releases; this
file mirrors the highlights and is the local source of truth between
tags.

Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/);
LibreCelik versioning follows [Semantic Versioning](https://semver.org/).

## [Unreleased] — 5.0.0

### Added

- An operation waiting behind another one on the same card shows "Waiting for
  another operation on this card...", and it is no longer reported as "the
  LibreSCRS card agent is not responding" while it waits.
- The Serbian eID plugin shows and prints every document type the middleware
  reads: identity card, identity card for foreigners, residence permit
  (document name, purpose of stay, note, card number) and official service ID
  (blood group, a Service section, no address or expiry date). Unknown document
  types render as the identity card.
- Settings → Trust now says whether the publisher of the installed country
  master list was established or only seen, shows the fingerprint to recognise
  an unestablished one by, and shows when the list was accepted.
- A signing key that waits to be activated is named: activating its PIN offers
  to activate that key too when it is the only one waiting, and a key behind a
  PIN already in use gets its own "Activate the key" button in the PIN dialog
  (reached from the PIN's menu even when the PIN cannot be changed). A key the
  card says only its issuer can activate shows that guidance instead.
- With several signing certificates on a card, each row of the Sign menu says
  what the certificate is for (qualified electronic signature, signature or
  authentication), who issued it and until when it is valid, so two
  certificates in the same name can be told apart.
- A certificate that does not match the key on the card is marked "View only"
  and offers no signing.
- The error "the key cannot be used until a step that this software does not
  offer for it has been completed" has its own message in every language.
- A refused B-LT or B-LTA signature says why and what to do, in every language,
  instead of "The signing engine reported an error": the certificate's issuer
  is not in the Trusted Lists that could be loaded, the signing certificate
  could not be confirmed as valid, or the timestamp server's certificate could
  not be.

### Fixed

- The right-click menu of a certificate opens and signs with the certificate it
  was opened over, even when the card is read again while the menu is open.
- A card that the agent is still recognising shows "Reading card" on its own
  page instead of being called unrecognised; it is judged once, when the agent
  has recognised it, and a refresh brings it along if that moment was missed.
- Choosing another reader while a card is still being read no longer cancels
  that read: the card's page gets all of its data, photo included, and the
  status bar no longer says the operation was cancelled.
- A read that succeeds after **Try again** clears the reason the failed
  attempt left on the status bar.
- The reader selector shows the reader's name, or "Card reader" until the
  reader is known, instead of an internal id such as "obj/9".
- A card the agent will not read identity data from, but that has certificates
  or keys, is now shown (with its certificates, or as a generic token page)
  instead of vanishing from the window with a "card not supported" notice.
- Removing a card while its certificate details, or a certificate's menu,
  were open no longer crashes LibreCelik.
- On Linux, opening LibreCelik — and **Try again** — now starts the card agent
  when it is installed but not running, instead of waiting for something else
  to start it. **Try again** is unavailable while that start is under way, so
  pressing it again does not ask for a second one.
- Settings opened while the agent was unavailable read the agent's
  configuration once it becomes available, so saving no longer replaces its
  timestamp server list with the one entry just added.
- While Settings saves, its controls other than **Cancel** are disabled: a
  second **OK** no longer starts a second save, **Cancel** stops the save, and
  a newly chosen language is kept only once the save has succeeded.
- Guidance for a blocked PIN in the card's PIN list is shown in the selected
  language, as in the PIN dialog.
- Built with Qt 6.11, LibreCelik no longer crashes at start on macOS 27.2, and
  printing a card report no longer takes the same path: the application icon
  and every image in a printout reach the system without an ICC colour profile
  tag (Qt 6.11 releases the colour space built from that tag too early). The
  pixels are converted to sRGB first, so the colours do not change.

### Changed

- When the card agent is not installed, the window offers **Try again** and a
  link to the installation guide.
- A second start of LibreCelik brings up the window that is already open
  instead of opening another one.
- Signed files are named and written the way every LibreSCRS client does it;
  when the name is taken the next free one is used, for example
  `report-signed (2).pdf`, and a file is never overwritten, even by two
  signings of the same document finishing at the same time.
- The signing wizard offers only the timestamp authorities the agent is
  configured with, and the one it last used.
- An operation the agent stops reporting on ends as a timeout.
- The PIV card page is gone: no card ever reached it. PIV cards are shown on
  the token page, with their certificates and PINs, as before.
- For packagers: the card pages are linked into the application and no
  `gui-plugins` directory is installed; the package depends on exactly the
  agent client library version it was built with. The build options are now
  `LIBRESCRS_AGENT_FROM_SOURCE=OFF` (use an installed agent client) and
  `LIBRESCRS_WERROR`, and the tests use the system's GoogleTest.

### Changed

- Built against the agent client whose certificates carry each key's ID, type,
  size and key-agreement capability (new trailing members of the D-Bus
  certificate result); no visible change.

- Built against the agent client whose certificates carry the card's
  per-operation consent rule (a new trailing member of the D-Bus certificate
  result); no visible change.

- **LibreCelik no longer opens the card itself.** Every smart-card session now
  goes through the agent, and the credential dialogs are launchers for the
  agent's PIN verbs rather than card drivers: the PIN, CAN and MRZ a flow
  needs are collected by the agent's own prompter, in the agent's own
  process, and never seen, stored or carried here. Running LibreCelik without
  the agent installed and reachable is no longer supported.

- **On macOS, LibreCelik ships in the LibreSCRS disk image, beside LibreMac.**
  This repository no longer publishes a macOS disk image of its own: LibreMac's
  release carries one disk image with both applications, signed inside out, and
  packages LibreCelik from the matching revision of this repository. When the
  agent is missing, LibreCelik launches LibreMac and starts its agent.

- **The macOS bundle carries no update channel.** The macOS disk image is not
  distributed through an update framework, and LibreCelik bundles its Qt and
  its image codecs there, so a security fix in any of them is a new release.
  Re-download from the releases page.

### Added

- **Every release carries a source tarball this project built**, cosigned and
  listed in the signed `SHA256SUMS` manifest like every other asset — so the
  manifest a release publishes is larger than it was. This project is packaged
  from binaries rather than from source, so the tarball is here to put the
  exact sources beside the builds made from them: a release is auditable
  without trusting an archive somebody else generated. It is a function of the
  commit — every member carries the commit's own timestamp, owner `0/0` and a
  mode no umask can widen.

- **Native `deb` and `rpm` packages, and an AppStream entry.** Debian 13,
  Ubuntu 26.04 LTS, Fedora 43 and 44, and openSUSE Tumbleweed. LibreCelik needs
  none of the root-owned system files that force the agent into a distribution
  package, so this is a quality decision rather than a necessity. Install it
  beside the agent's packages, in the same transaction.

  On Arch and Manjaro, `packaging/arch/PKGBUILD` builds `librecelik` from the
  signed release tag, beside the recipes of the middleware, the agent and
  LibreKDE.

  The AppStream component did not exist before, which meant no software centre
  could list the application at all. It is now written, installed by the build,
  and validated during the build by both packaging systems — an invalid
  component and a missing one look the same to a software centre, and only a
  validator tells them apart.


### Changed

- **Logging categories are named with the project's full name:**
  `rs.librescrs.librecelik.<subsystem>` for `general`, `smartcard`,
  `printing`, `certificates` and `plugin`, where 4.x spelled the prefix
  `rs.libresc.`. The category string is what a logging rule filters on and
  what journald shows, so a rule written for 4.x matches nothing on 5.0:
  rewrite `rs.libresc.librecelik.*` to `rs.librescrs.librecelik.*` in
  `QT_LOGGING_RULES` or `qtlogging.ini`. Every other public name this stack
  owns already spells the project out (`org.librescrs.*` on the bus,
  `librescrs-*` on disk); this was the last abbreviated one, and a major
  release is the only place it can change.

### Removed

- **The AppImage.** LibreCelik reads cards only through the agent, and the agent
  cannot ride in an AppImage: it is a per-user systemd service on the session
  bus behind polkit, which only a system package can install. Without it the
  AppImage started and found no card, and on Ubuntu 24.04, the system it was
  built for, there is no agent package to install. On Linux, install the
  `librecelik` package for your distribution beside the agent's.

- **The 4.2 settings importer** — it copied a 4.2 installation's `QSettings`
  onto the agent's configuration item by item and re-ran on every transition
  to Ready. Carrying the previous major's configuration is the previous
  major's job, and this is the release that ends it. Two consequences you can
  see, both deliberate: `signing/tsaUrls` and `tsl/entries` no longer prefill
  from the old store, and `signing/defaultLevel`, `signing/reason` and
  `signing/location` are not carried over. A profile that still holds those
  keys is told once, in Settings, that they are no longer imported.

- **An unused utility header** — its single macro (`DISABLE_COPY_MOVE`)
  already had no user at the 4.2.0 tag.
- **Four helpers with no caller since 4.2.0**: `certformat::bytesToHex`,
  `certformat::formatDate`, and the `TlDefault` / `defaultTrustedLists()` pair
  in the signing defaults. The two trusted-list URLs the latter held are not
  lost: the agent ships them as its own seed, with the same LOTL flags, and
  that is the copy the application actually uses.
- **`.apiboundary-allow.txt`** — the API-boundary exception list. It said it
  should be empty by the end of 4.0; it was, two majors later, so the exception
  mechanism went with the file rather than waiting to be used by accident.
- **Unused images** — the flags, logos, printer and status icons that were
  compiled into the application but never shown.
- **Card-page plugin metadata files** — the JSON beside each card page was
  embedded in the plugin and never read; the plugins are recognised by their
  interface identifier alone.
- **The `ENABLE_SIGNING` build option.** The signing interface is always
  built; turning it off left a window with no way to sign and nothing to gain.
- **The optional contributor hook scripts** (`pre-commit-clang-format.sh`,
  `pre-commit-i18n.sh`) and the macOS icon generator script. CI runs the same
  format and translation checks on every change.
- **The `coverage` CMake preset and `gcovr.cfg`.** No CI job or script
  measured coverage through them.

### Added

- **A signed SBOM for the macOS bundle, `sbom-librecelik-macos.cdx.json` in
  LibreMac's release** — LibreCelik
  published none before: the previous single `sbom.cdx.json` was produced by
  a source-pin reader that searched paths this repository does not have, so
  it listed nothing at all. The new
  bill is derived from the staging tree of the bundle it sits beside, by
  the same walk that already verifies every bundled library has a documented
  licence, and a release whose bill is missing or empty is now refused
  rather than published.

  Each component carries the sha256 of the object actually shipped, so a
  bill can be checked against the artefact beside it — the single exception
  is a macOS framework bundle whose binary cannot be read, which is listed
  with an empty hash list rather than with a digest of nothing.

### Changed

- **`--platform` is now required** by the bundled-licence checker and the
  third-party-notice generator. Omitting it applied every component's licence
  rather than the ones the build ships — a Linux-only entry could cover a macOS
  bundle and vice versa — and the docstring said outright that the default
  existed for callers that had not been updated. Every caller in the tree
  already passes it; a build on a system this project has no bundling story for
  now fails at configure time instead of embedding a notice for an artifact
  nobody built.

- **The API boundary now forbids the four smart-card bridge headers** —
  `pcsc_connection.h`, `secure_buffer.h`, `monitor.h` and `monitor_event.h`.
  They were left reachable while this application still drove a Qt listener and
  an async card reader off them. Neither exists here any more and nothing
  includes them, so the migration those headers were waiting on is finished.

### Added

- **Trust settings: country-signing anchors.** A new section under
  Settings → Trust installs the CSCA certificates an electronic
  passport's signature is checked against. It says where to obtain the
  file — the ICAO Public Key Directory at <https://pkddownload.icao.int/>,
  whose master-list download is public and needs no membership — and
  names the file to look for. The directory export carries a separately
  signed master list for every publishing country and installs in **one
  import**, with one authorization prompt. The section also shows what
  the agent currently holds: how many anchors, how many issuing
  countries, and whether a later list can be refused as a rollback.
  Where a collection has no single answer — which publisher, signed
  when — it says so instead of leaving a blank.

  The file is never read here: it is handed to the agent as an open
  descriptor and the agent decides what counts as a master list. There
  is deliberately no automatic download; fetching the file means
  accepting ICAO's terms, so a person does that themselves.

### Changed

- **Travel-document verification says why, not just whether.** Each
  security check is now carried and rendered on its own, so a check that
  could not be performed explains what is missing and what to do about
  it — a trust store nobody has set up yet no longer reads like an
  accusation against the document. The reasons appear in the printed and
  exported PDF report as well, not only on screen.

## 4.1.0 and 4.2.0

These two releases shipped before this file was kept per release, so they
have no section here and their GitHub release notes were auto-generated from
the commit log. They are recorded as predating the practice rather than
reconstructed after the fact: notes written now against what was actually
released three months ago would be a guess presented as a record.

## [4.0.0-rc2] — 2026-05-08

### Added — internationalisation (i18n) audit infrastructure

- New static-analysis tool `tools/i18n_audit.py` (v1.0.0, 23 self-tests)
  scans `src/`, `plugins/`, `test/` for missing or broken
  `changeEvent(LanguageChange)` → `retranslateUi()` paths and for
  `qtTrId` callsites outside the `retranslateUi()` transitive
  closure. Six audit dimensions land in rc2: D1, D2, D3, D5, D6, D8.
  Inline allowlist mechanism with mandatory reason text:
  `// i18n-audit: ignore D<n>, <reason>`. Documented end-to-end in
  `tools/README-i18n-audit.md`.
- New runtime tests:
  - `test/i18n_settings_state_test.cpp` (3 cases) — D7 coverage
    for the b23a825 regression class (preference-state widgets must
    reflect the effective application state) and modal-dialog
    survivability across language switches.
  - `test/i18n_plugin_retranslate_test.cpp` (5 cases, parameterised)
    — D9 coverage for every production plugin card widget
    (EidWidget, HealthWidget, EMRTDWidget, EuVrcWidget, PIVWidget).
- New CI job `i18n-audit` on every PR runs the audit's pytest
  self-test plus the strict audit run; uploads JSON dump as artefact.
  Required check.
- New opt-in pre-commit hook `scripts/pre-commit-i18n.sh` for
  incremental local checks (`--diff-since=HEAD`).

### Fixed — runtime retranslation gaps

Closed every retranslation gap identified by the audit's baseline
sweep (67 findings). 22 are heuristic-correct flags on classes that
retranslate naturally via Qt's mechanisms (PDF print formatters,
item-view models via `Qt::DisplayRole`, modal dialogs re-opened
fresh after language switch, transient menus / file dialogs); these
carry inline allowlist annotations as a permanent record. The
remaining 45 are real user-visible retranslate gaps now fixed:

- LC widgets (rebuild-tier, April 2026 spec):
  `src/aboutdialog.cpp` (drop duplicated ctor `setWindowTitle`),
  `src/document/tokensection.{h,cpp}` (cache `CardFieldGroup` for
  rebuild path), `src/utils/securitystatuswidget.{h,cpp}` (cache
  `SecurityStatus`, extract `refreshSummaryRows` and
  `rebuildDetailRows` helpers), `src/settings/settingsdialog.cpp`
  (single source of truth in `retranslateUi`), `src/signing/
  fileselectionpage.{h,cpp}` and `src/signing/
  signatureplacementpage.{h,cpp}` (extract `retranslateUi` from
  inline `changeEvent` blocks).
- LC widget (rebuild-tier):
  `src/certificate/certificateviewerwidget.{h,cpp}` (add
  `changeEvent` + `retranslateUi`).
- Plugin widgets (rebuild-tier across `.so`):
  `plugins/{rs-eid,rs-health,emrtd,eu-vrc,piv}/*widget.{h,cpp}`
  — every plugin's `retranslateUi` now tears down the outer
  CollapsibleSection and rebuilds from cached `CardData::groups`
  (or, for `HealthWidget`, from a separate `rawGroups` cache so
  `transformPermanentlyValid`'s mutation does not block
  language switching).
- `plugins/emrtd/emrtdwidget`: dead methods `showAuthRequired` /
  `showError` removed.

### Documented

- `CONTRIBUTING.md` adds a new "i18n discipline" section covering the
  static audit, runtime tests, contributor obligations on new
  `qtTrId` callsites (triple consistency, transitive reachability,
  canonical inline allowlist), and the locale-stable-wordlist
  amendment process.
- `tools/README-i18n-audit.md` documents the audit tool's usage,
  exit codes, allowlist syntax, and the canonical reason phrasings.

### Audit baseline numbers (rc2)

| Metric | Count |
|---|---|
| Total findings (baseline) | 67 |
| Allowlisted (heuristic-correct, no user-visible bug) | 22 |
| Fixed (real retranslate gaps closed) | 45 |
| Active findings post-rc2 | **0** |
| New runtime tests added | 8 (3 D7 + 5 D9) |
| LC widget files touched (rebuild remediation) | 6 |
| Plugin widget files touched | 5 (one per plugin) |
| LC tests passing | 115/115 (10 PIN-gated skips unrelated) |
