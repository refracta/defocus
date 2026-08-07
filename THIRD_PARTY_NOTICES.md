# Third-party notices

The upstream archive and this port retain the original notices distributed
with Defocus.  Important web-build dependencies are summarized here.

- **Defocus** — Copyright 2024 Jeff Lait; BSD 3-Clause-style terms in
  `src/LICENSE.TXT`.
- **libtcod 1.15.1** — BSD 3-Clause.  The web build downloads the exact tag
  resolving to commit `f228e723f374e231d0d688c6d7f6626a98cc32ac`, verifies
  its archive hash, and applies the documented Emscripten compatibility patch.
- **SDL 2** — zlib license; supplied by Emscripten for the web build.
- **coi-serviceworker 0.1.7** — MIT license; vendored from commit
  `7b1d2a092d0d2dd2b7270b6f12f13605de26f214` so GitHub Pages can provide the
  cross-origin isolation required by WebAssembly threads.
- **mimalloc 2.1.2** — MIT license; included in the original archive.  The web
  target uses Emscripten's allocator instead of the bundled native binary.
- **Nanum Gothic** — Copyright 2010 NAVER Corporation; SIL Open Font License
  1.1.  The unmodified font used by the Korean browser overlay is distributed
  with its OFL notice.

The `.map` room files are identified as public domain in the upstream license.
`mt19937ar.c` retains its own BSD-style notice.
