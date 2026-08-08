# Defocus web port

This branch ports the Seven Day Roguelike release of Defocus to WebAssembly.
The game retains its threaded engine and four-worker simulation pool.  The
build uses Emscripten pthreads, a preallocated eight-worker browser pool, a
shared WebAssembly memory, and `PROXY_TO_PTHREAD`; it does not include a
single-thread fallback.

Defocus temporarily clones many maps while branching between possible worlds.
The shared WebAssembly heap starts at 256 MiB and can grow dynamically up to
the wasm32-compatible 2 GiB limit, so a large defocus operation is not limited
by the initial heap size.

## Build and run locally

Install and activate Emscripten 6.0.6, then run:

```sh
make -C web
make -C web serve
```

Open <http://127.0.0.1:8000>.  `serve.py` sends the COOP/COEP headers required
by `SharedArrayBuffer` and WebAssembly pthreads.

The build downloads the exact libtcod 1.15.1 tag archive.  Its SHA-256 is
verified before extraction.  That tag resolves to upstream commit
`f228e723f374e231d0d688c6d7f6626a98cc32ac`.  The small patch in
`web/libtcod-1.15.1-emscripten.patch` fixes modern libc++'s byte-buffer type
and selects libtcod's software SDL2 renderer in an Emscripten pthread.  All
game logic still runs as native WebAssembly code.  The Pages artifact includes
Defocus's license, libtcod's BSD license, and the font notice.

## Korean localization

The browser language or the English/한국어 buttons select the runtime
language.  Korean coverage includes the narrative database, help, menus,
generated items and creatures, status text, and dynamic action/combat
messages.  `tools/check_localization.py` verifies catalogue keys, Unicode NFC,
and runtime placeholders.

Defocus's bitmap tileset does not contain Hangul.  The port keeps map and
ASCII glyphs on libtcod's SDL canvas and draws Unicode UI cells on a separate
transparent canvas.  This avoids modifying the game simulation or replacing
the original tileset.  The overlay uses the unmodified Nanum Square font
(SHA-256 `5a51deae5237435d9a0bc0cc6cc30619a914b29801f895698cfdacadcad06e94`)
under the SIL Open Font License 1.1.

## GitHub Pages

GitHub Pages cannot configure repository-specific response headers.  The site
therefore vendors `coi-serviceworker` v0.1.7 from commit
`7b1d2a092d0d2dd2b7270b6f12f13605de26f214`.  On a first Pages visit it
installs a same-origin service worker and reloads once.  The worker adds
COOP/COEP headers before `index.js` starts.

Private browsing modes which disable service workers cannot run this threaded
build.  Current Chrome, Edge, and Firefox releases are the intended targets.

Pushes to `release-7drl-web` are built and deployed by
`.github/workflows/pages.yml`.  The deployed page retains a visible link to
the [original Defocus page](http://www.zincland.com/7drl/defocus/).

## Saves

Saved progress is stored at `/save/defocus.sav` in Emscripten's IDBFS mount.
The browser database is restored before `main()` starts and flushed after a
save is written or consumed.  This preserves Defocus' original one-shot save
semantics across page reloads.
