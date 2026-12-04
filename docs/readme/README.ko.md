<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- 백업: 전체 백업 카드(최신 아카이브, 백업, 복원, 계획, 콘솔별 아카이브) 추가; 휴지통은 ≡ 작업으로 이동.
- 전체 백업: 게임을 체크하면 모든 게임(내부, 외장 드라이브, 콘솔이 설치, .pkg 패키지)을 실제 합계로 포함합니다.
- 전송 › 전체 백업 › 복원: 전체 백업(드라이브, NAS)을 고르고 보고서('SSD가 멀쩡하다면', 'SSD를 잃었다면')를 본 뒤, 아무것도 건드리지 않고 범주별로 콘솔과 비교한 계획을 확인합니다.
- 안전한 순서로 복원(설정, 저장 데이터, 앱, 게임, 캡처): 콘솔에 있는 더 최신 파일은 유지되고, 교체되는 내용은 먼저 따로 보관되며, 게임 중에는 절대 하지 않습니다. 계정과 시스템: 나중에 안내.
- 전체 백업 › 복원: 저장 데이터를 검증된 가져오기로 하나씩(게임 종료, 안전 사본, 최종 확인) 선택한 프로필에 복원합니다. 다른 PS5에서 온 경우 백업의 각 프로필을 이 콘솔의 프로필과 연결합니다(TV는 Options, 웹은 메뉴). 다시 서명합니다.
- 복원: '아카이브 확인'은 전체 백업의 모든 파일을 다시 읽고(매니페스트 지문) 무엇이든 복원하기 전에 없거나 손상된 파일을 알려 줍니다.
- 전체 백업: Backup Center 설정(계획, 에뮬레이터, 동기화 설정, 비밀번호를 뺀 장치)이 아카이브에 들어갑니다. 복원 시 없는 계획이 돌아오고 다시 연결할 장치가 표시됩니다.
- 전체 백업 › 보고서 › 직접 할 일: 재개 목록을 순서대로(콘솔 이름, 부팅, 계정 ID, 앱, 저장 데이터, 연결, 리모트 플레이, 기기, Sony 백업), 각 단계를 콘솔에서 확인.
- 플랜: '플레이할 때마다'는 방금 닫은 게임의 세이브를 1분 뒤 플랜의 대상 위치로 백업합니다.
- Sony 백업: 내부 저장소, 다른 USB, NAS, 클라우드 또는 다른 PS5로 복사한 뒤, 복원할 때 USB 드라이브로 되돌립니다.
- 시작하기 › USB 드라이브에 Sony 백업: Sony 화면까지 안내, 돌아오면 새 백업 인식, 확인 후 NAS 또는 클라우드로 검증된 복사.
- 전체 백업 › 보고서 › 트로피: 안내 복원, 원본·대상 프로필 선택, 미리 복사와 되돌리기; 다른 PS5에서는 같은 계정일 때만.
- 전송: 기본은 간단 모드(복사 또는 이동). 압축, 동기화, 전체 백업, 파일은 ≡ 작업 › 전문가 모드에서.
- 진행 중인 전송이 관리자로 바뀝니다: 진행 중, 대기 중, 완료, 실패; 일시 정지, 재개, '맨 앞으로', 모두 일시 정지.
- 전송 › .pkg 패키지: 콘솔이 설치한 게임이 표시되며 복사, 이동(확인 한 번), 제거할 수 있습니다. 게임 카드에서도 가능(△ › 보내기… / 제거).
- 전송: NAS에서 다른 NAS로, 파일을 통해 (검증된 복사).
- 휴지통: 「모두 되돌리기」로 같은 날 옮겨진 모든 항목을 한 번에 되돌립니다.
- NAS로 보낼 때 작은 파일은 세 연결로 동시에 전송: 전체 백업이 더 빨라집니다.
- 원격 PS5: PS5가 공유기 포트를 직접 열고(UPnP, NAT-PMP) 무엇이 막고 있는지 알려 줍니다.
- 새 장치: SFTP NAS(비밀번호 또는 키, 연결할 때마다 NAS 키 확인)와 NFS NAS(공유 폴더 자동 검색), TV와 웹 모두에서.
- 친구에게 세이브나 게임을 보냅니다. 항상 친구 TV에서 “수락”한 뒤에만 보내며, 친구의 세이브를 먼저 백업하고, 준 접근 권한은 그 전송에만 쓰입니다.
- PS4 세이브: PS5 세이브처럼 콘솔에 되돌립니다(세이브 이미지와 키). 사본이나 전체 백업에서, 같은 안전 사본과 같은 확인을 거칩니다.
- 처음 설치할 때 네 화면: 환영, 핵심, 자매 앱, 휴대폰. 업데이트 후에는 절대 나오지 않습니다.
- 설정: PS5 Center와 같은 이름과 순서의 11개 항목. 모든 설정이 자리를 지키며, □(웹에서는 알약 버튼)로 항목 안의 부분을 오갑니다.
- 알림: 하나씩 읽음으로 표시하거나 삭제; 최신이 위에; '모두 읽음으로 표시'.
- PS5 Center: 모든 콘솔을 관리하는 자매 앱. Backup Center의 엔진을 함께 쓰고, 전용 웹 페이지(포트 52372)가 있으며, Backup Center에서 설치합니다.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — 홈 화면" width="88%">
</p>

[시작하기](../guides/01-start.ko.md) · [미디어](../media.md)

# PS5 Backup Center

**게임을 다운로드하고 설치하고 전송하세요.** 로컬 네트워크에서 페어링한 PS5의 게임을 받으세요. TV나 브라우저에서 PS5, USB 드라이브, NAS, 클라우드 간 저장 데이터를 백업하고 비교하고 동기화하고 복원하세요. PS5 앱과 DLC, Switch 및 호환 에뮬레이터 저장 데이터도 관리할 수 있습니다.

[새로운 기능 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**나의 컬렉션. 나의 진행 상황. 나의 백업.**

백업이 필요한 항목을 찾고 기존 사본을 비교하며 기기 간 교환을 정리하세요. PS5 Backup Center는 목록, 백업, 동기화, 전송을 TV와 브라우저에 모읍니다.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**팔로우** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

자유 소프트웨어. 구독 없음.

## 할 수 있는 일

- 게임, 앱, ROM을 살펴보고 전체 콘텐츠, 저장 데이터, 상태 또는 지원 설정을 선택합니다.
- 보관된 사본을 비교하고 버전을 관리하며 선택적 순환 보관이 있는 예약 계획을 만듭니다.
- TV 앱을 닫아도 엔진이 계속 실행되어 브라우저에서 작업을 확인할 수 있습니다.

## 라이브러리 · 동기화

보관용 백업과 현재 플레이에 사용하는 저장 데이터는 다릅니다. PS5 사이 또는 NAS와 유지할 사본을 선택하세요. 본체마다 로컬 사용자 ID가 다를 수 있어 대상 계정이 중요합니다. Switch ↔ Eden / ProsperoEden은 Switch에서 JKSV와 ftpd를 사용합니다. 앱과 지원 설정에는 별도 비교 규칙이 있습니다. 전체 게임은 전송에서 처리합니다.

## 3.0의 새로운 기능

- 기기 화면에서 NAS나 콘솔을 추가하고 저장 전에 대상을 확인합니다. NAS는 지원 프로토콜을 선택해 연결을 시험하고 폴더를 고릅니다. PS5끼리는 페어링 코드를 확인하며 Switch는 ftpd와 JKSV 내보내기를 준비합니다. FTP / FTPS, SMB, WebDAV를 지원합니다. ‘용도’에서 NAS를 세이브 데이터, 동기화 또는 둘 다에 쓸지 선택합니다.
- 클라우드는 기기 › 클라우드를 엽니다. S3 서비스(Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…)를 고르고 키를 입력합니다. QR 코드를 쓰면 같은 양식이 휴대폰에서 열려 키를 붙여 넣을 수 있습니다. 또는 pCloud, Koofr, Nextcloud를 내 계정으로 연결합니다. 휴대폰에서 Google Drive와 개인 OneDrive를 연결하세요. 개발 기간에는 Dropbox 등록이 제한됩니다.
- 전체 화면 키보드.

## 2.98 새 기능

- **다른 PS5의 라이브러리**: 그 PS5의 게임, 앱, 세이브를 여기서 둘러보고(TV와 웹) 원격으로 백업합니다.
- **파일**: 이 PS5, USB, NAS, Switch, 다른 PS5 사이에서 모든 파일을 복사·이동·삭제합니다. 삭제는 여러 번 확인합니다.
- **게임 삭제**: 여기 또는 다른 PS5에서. 세이브는 먼저 백업됩니다.
- FTP/FTPS와 함께 **SMB 2/3**(Windows, Synology, QNAP), **Églantine**(Switch 2), 앱에서 본체 재시작.
- 집 밖의 PS5와 연결하는 선택형 암호화 **인터넷 연결**(포트 52373). 로컬 네트워크는 포트 52370.

## 설치

1. [최신 버전](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest)에서 `PPSA99950.zip`을 내려받고 SHA-256을 확인합니다(`SHA256SUMS`).
2. 압축을 풀고 `PPSA99950` 폴더를 본체의 `/data/homebrew/`에 복사합니다(FTP 또는 USB).
3. 홈브루 런처에서 **PS5 Backup Center**를 엽니다. 앱이 엔진을 직접 시작합니다. 선택: 릴리스의 `…-engine.elf`는 ELF 로더(포트 9021)로 엔진만 시작합니다.

앱이 이 저장소에서 새 버전을 스스로 확인하고 홈에서 알려 주며 설치할 수 있고, 이전 버전으로 되돌릴 수도 있습니다.

## TV / Web

- **홈**
- **라이브러리**
- **플레이 데이터**
- **세이브 데이터**
- **동기화**
- **전송**
- **기기**
- **작업**
- **설정**

## 설정

19개 언어와 8개 테마를 선택할 수 있습니다. 효과음, 배경 음악, 음량은 따로 설정합니다. 연결을 바꾸기 전에 소스, 무시한 항목, 사용자와 기기를 확인합니다. 새 소식에서 변경 사항을 다시 읽을 수 있습니다. 감사의 말에는 제작자, 라이선스와 소스가 있습니다.

## 다른 프로젝트

PS5 Center는 범위와 로드맵을 함께 구체화할 더 폭넓은 미래 프로젝트입니다. 게임과 앱 관리에 국한되지 않으며 아직 개발되지 않았습니다. PS5 Connector는 커넥터와 기존 솔루션으로 콘솔 기능을 확장하는 방안을 연구합니다. NAS, 공유, USB는 예시이며 확정된 범위가 아닙니다. 시제품이나 출시일은 발표되지 않았습니다.

## 후원

PS5 Backup Center는 무료이며 앞으로도 무료입니다. 도움이 되었다면 개발을 후원할 수 있습니다(앱에서는 오른쪽 위 ♥). 암호화폐는 아래 표에 있으며 표시된 네트워크로만 보내 주세요. 선물, Ko-fi, Patreon, 프로젝트 목표: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## 시작하기

- [시작하기](../guides/01-start.ko.md)
- [일상적인 백업과 복원](../guides/02-everyday.ko.md)
- [대상 및 페어링된 콘솔](../guides/03-destinations.ko.md)
- [게임과 전송](../guides/04-transfers.ko.md)
- [에뮬레이터와 ROM](../guides/05-emulators.ko.md)
- [설정과 업데이트](../guides/06-settings.ko.md)
- [문제 해결](../guides/07-troubleshooting.ko.md)
- [개발자 안내](../guides/08-developers.ko.md)
- [프로젝트와 후원](../guides/09-project.ko.md)
