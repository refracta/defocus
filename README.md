# Defocus

Jeff Lait가 2024 Seven Day Roguelike Challenge에서 만든 **Defocus**의 소스
보존본과 비공식 한국어 WebAssembly 포트입니다.

- [브라우저에서 플레이](https://refracta.github.io/defocus/)
- [원작 7DRL 페이지](http://www.zincland.com/7drl/defocus/)
- [itch.io 배포 페이지](https://jmlait.itch.io/defocus)

`release-7drl` 브랜치는 저자가 배포한 `defocus_7drl.zip`을 변경 없이
보존합니다. `release-7drl-web` 브랜치는 같은 C++ 게임을 Emscripten으로
다시 빌드하며, 원래의 스레드 엔진과 네 개의 시뮬레이션 worker를 유지합니다.
브라우저 저장은 IndexedDB에 보존됩니다.

웹판은 브라우저 언어 또는 페이지의 언어 선택에 따라 English/한국어를
사용합니다. 한국어판은 메뉴뿐 아니라 도움말, 아이템·몬스터 설명, 상태 표시,
전투와 행동 메시지를 포함하며, 기존 ASCII 맵 위의 별도 Unicode 레이어로
한글을 렌더링합니다.

빌드 방법과 브라우저 제약은 [WEB_PORT.md](WEB_PORT.md), 원본 식별 정보는
[UPSTREAM.md](UPSTREAM.md), 의존성 고지는
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)를 참고하십시오.

Defocus의 원본 소스는 Jeff Lait의 BSD 3-Clause형 라이선스를 따릅니다.
이 저장소는 비공식 보존·포팅 프로젝트이며 원작자의 공식 저장소가 아닙니다.
