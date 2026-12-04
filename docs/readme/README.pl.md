<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Kopie: karta Pełna kopia (ostatnie archiwum, Utwórz kopię, Przywróć, plan, archiwa według konsoli); Kosz przechodzi do ≡ Akcje.
- Pełna kopia: zaznaczenie gier bierze wszystkie gry (wewnętrzna, dyski zewnętrzne, zainstalowane przez konsolę, pakiety .pkg), z prawdziwą sumą.
- Transfery › Pełna kopia › Przywróć: wybierz pełną kopię (dyski, NAS), zobacz raport — „jeśli twój dysk SSD jest cały” i „jeśli twój dysk SSD przepadł” — a potem plan, który porównuje każdą kategorię z konsolą, niczego nie zmieniając.
- Przywracanie w bezpiecznej kolejności (ustawienia, zapisy, aplikacje, gry, nagrania): nowszy plik na konsoli zostaje, to, co jest zastępowane, najpierw trafia na bok, nigdy podczas gry. Konta i system: później z przewodnikiem.
- Pełna kopia › Przywróć: zapisy są przywracane po kolei przez sprawdzony import (gra zamknięta, kopia bezpieczeństwa, kontrola końcowa) na wybrany profil; z innej PS5 każdy profil z kopii jest wiązany z profilem tutaj (Options na TV, menu w przeglądarce), z ponownym podpisaniem.
- Przywracanie: „Sprawdź archiwum” ponownie odczytuje każdy plik pełnej kopii (sumy z manifestu) i wymienia brakujące lub uszkodzone pliki, zanim cokolwiek zostanie przywrócone.
- Pełna kopia: ustawienia Backup Center (plany, emulatory, preferencje synchronizacji, urządzenia bez haseł) są w archiwum; przy przywracaniu wracają brakujące plany, a urządzenia do ponownego połączenia są wymienione.
- Pełna kopia › raport › Zrób sam: lista powrotu po kolei (nazwa konsoli, uruchamianie, identyfikatory kont, aplikacje, zapisy, połączenia, Gra zdalna, urządzenia, kopia Sony), każdy krok sprawdzony na konsoli.
- Plany: „Po każdej rozgrywce” kopiuje zapis właśnie zamkniętej gry, 1 min później, do miejsca docelowego planu.
- Kopia Sony: skopiowana na pamięć wewnętrzną, inny pendrive, NAS, chmurę lub drugą PS5, a potem przywrócona na pendrive do odtworzenia.
- Zaczynamy › Kopia Sony na pendrive: przewodnik do ekranu Sony, nowa kopia rozpoznana po powrocie, potwierdzenie, potem sprawdzona kopia na NAS lub do chmury.
- Pełna kopia › raport › Trofea: przywracanie z przewodnikiem, wybór profilu źródłowego i docelowego, kopia przed i cofnięcie; z innej PS5 tylko przy tym samym koncie.
- Transfery: domyślnie tryb prosty (Kopiuj lub Przenieś); ≡ Akcje › Tryb eksperta dla Kompresji, Synchronizacji, pełnej kopii i plików.
- Transfery w toku stają się menedżerem: W toku, Oczekujące, Zakończone, Nieudane; pauza, wznowienie, „Przenieś na początek”, wstrzymaj wszystko.
- Transfery › Pakiety .pkg: gry zainstalowane przez konsolę są widoczne, można je kopiować, przenosić (jedno potwierdzenie) i odinstalowywać; także z karty gry (Trójkąt › Wyślij do… / Odinstaluj).
- Transfery: z jednego NAS na drugi, przez Pliki (kopia sprawdzona).
- Kosz: „Przywróć wszystko” przywraca naraz wszystko, co trafiło tam tego samego dnia.
- Do NAS małe pliki idą trzema połączeniami równolegle: pełna kopia działa szybciej.
- PS5 zdalnie: PS5 sama otwiera swój port w routerze (UPnP, NAT-PMP) i mówi, co blokuje.
- Nowe urządzenia: NAS przez SFTP (hasło lub klucz; klucz NAS jest sprawdzany przy każdym połączeniu) i przez NFS (udział znajdowany sam), na TV i w przeglądarce.
- Wyślij zapis lub grę znajomemu, zawsze dopiero po „Zaakceptuj” na jego telewizorze: jego zapis jest najpierw zachowywany, a dany dostęp służy tylko tej przesyłce.
- Zapisy PS4: wracają na konsolę jak zapisy PS5 (obraz i klucz zapisu), z kopii lub z pełnej kopii, z tą samą kopią bezpieczeństwa i tym samym sprawdzeniem.
- Przy pierwszej instalacji cztery ekrany: Witaj, Najważniejsze, Aplikacja siostrzana, Telefon. Nigdy po aktualizacji.
- Ustawienia: 11 działów z nazwami i kolejnością z PS5 Center; każde ustawienie zostaje na swoim miejscu, □ (lub pigułki w przeglądarce) przechodzi między częściami działu.
- Powiadomienia: każde można oznaczyć jako przeczytane lub usunąć; najnowsze na górze; „Oznacz wszystko jako przeczytane”.
- PS5 Center, siostrzana aplikacja do zarządzania wszystkimi konsolami: dzieli silnik z Backup Center, ma własną stronę WWW (port 52372) i instaluje się z Backup Center.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Ekran główny" width="88%">
</p>

[Pierwsze kroki](../guides/01-start.pl.md) · [Media](../media.md)

# PS5 Backup Center

**Pobieraj, instaluj i przenoś gry.** Odbieraj gry ze sparowanej PS5 w sieci lokalnej. Twórz kopie, porównuj, synchronizuj i przywracaj zapisy między PS5, dyskami USB, NAS i chmurą z telewizora lub przeglądarki. Zarządzaj aplikacjami i DLC PS5 oraz zapisami Switch i zgodnych emulatorów.

[Nowości 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**Twoja kolekcja. Twoje postępy. Twoje kopie zapasowe.**

Sprawdź, co wymaga kopii zapasowej, porównaj istniejące kopie i uporządkuj wymianę danych między urządzeniami. PS5 Backup Center łączy katalog, kopie, synchronizację i transfery na telewizorze oraz w przeglądarce.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Obserwuj nas** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Wolne oprogramowanie. Bez abonamentu.

## Co możesz zrobić

- Przeglądać gry, aplikacje i ROM-y; wybierać pełną zawartość, zapisy, stany lub obsługiwane ustawienia.
- Porównywać kopie, zarządzać wersjami i tworzyć harmonogramy z opcjonalną rotacją.
- Śledzić zadania w przeglądarce, gdy silnik działa po zamknięciu aplikacji telewizyjnej.

## Biblioteka · Synchro

Przechowywane kopie i aktywne zapisy to różne rzeczy. Wybierz kopie między PS5 lub z NAS-em. Lokalne identyfikatory mogą się różnić: ważne jest konto docelowe. Switch ↔ Eden / ProsperoEden używa JKSV i ftpd na Switchu. Aplikacje i ustawienia mają własne reguły. Pełne gry obsługuje sekcja Transfery.

## Nowości w 3.0

- Dodaj NAS lub konsolę w urządzeniach i sprawdź tożsamość przed zapisaniem. Dla NAS wybierz obsługiwany protokół, przetestuj połączenie i wybierz folder. Między PS5 potwierdź kod parowania; dla Switch przygotuj ftpd i eksport JKSV. Obsługiwane są FTP / FTPS, SMB i WebDAV. „Używany do” określa, czy NAS przechowuje zapisy, synchro, czy oba.
- Aby użyć chmury, otwórz Urządzenia › Chmura: wybierz usługę S3 (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) i wpisz jej klucze — kod QR otwiera ten sam formularz na telefonie, aby je wkleić — albo pCloud, Koofr, Nextcloud z własnym kontem. Połącz Google Drive i osobiste konto OneDrive z telefonu. Rejestracja w Dropbox jest ograniczona na etapie rozwoju.
- Pełna klawiatura ekranowa.

## Nowości w 2.98

- **Biblioteka drugiej PS5**: przeglądaj stąd jej gry, aplikacje i zapisy (TV i web) i twórz ich kopie zdalnie.
- **Pliki**: kopiuj, przenoś lub usuwaj dowolne pliki między tą PS5, USB, NAS-em, Switchem i drugą PS5; usuwanie wymaga kilku potwierdzeń.
- **Odinstalowanie gry**, tutaj lub na drugiej PS5; zapisy są najpierw kopiowane.
- **SMB 2/3** (Windows, Synology, QNAP) obok FTP/FTPS; **Églantine** (Switch 2); restart konsoli z aplikacji.
- Opcjonalne, szyfrowane **połączenie przez Internet** z PS5 poza domem (port 52373); w sieci lokalnej port 52370.

## Instalacja

1. Pobierz `PPSA99950.zip` z [najnowszej wersji](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) i sprawdź SHA-256 (`SHA256SUMS`).
2. Rozpakuj i skopiuj folder `PPSA99950` do `/data/homebrew/` na konsoli (FTP lub USB).
3. Uruchom **PS5 Backup Center** z launchera homebrew: aplikacja sama uruchamia swój silnik. Opcjonalnie: `…-engine.elf` z wydania uruchamia sam silnik z loadera ELF (port 9021).

Aplikacja sama sprawdza nowe wersje w tym repozytorium, pokazuje je na ekranie głównym i może je zainstalować, z powrotem do poprzedniej wersji.

## TV / Web

- **Start**
- **Biblioteka**
- **Postępy**
- **Zapisy**
- **Synchro**
- **Transfery**
- **Urządzenia**
- **Zadania**
- **Ustawienia**

## Ustawienia

Wybierz jeden z 19 języków i ośmiu motywów. Dźwięki, muzyka i głośność są oddzielne. Sprawdź źródła, ignorowane elementy, użytkowników i urządzenia przed zmianą powiązań. W nowościach odczytasz zmiany. Podziękowania zawierają autorów, licencje i źródła składników.

## Pozostałe projekty

PS5 Center to szerszy przyszły projekt, którego zakres i plan rozwoju zostaną ustalone wspólnie. Nie ogranicza się do zarządzania grami i aplikacjami i nie został jeszcze opracowany. PS5 Connector bada rozszerzanie możliwości konsol przez złącza i istniejące rozwiązania. NAS, zasoby współdzielone i USB to przykłady, a nie zamknięty zakres. Nie ogłoszono prototypu ani terminu.

## Wesprzyj

PS5 Backup Center jest darmowy i taki zostanie. Jeśli aplikacja ci pomaga, możesz wesprzeć jej rozwój (w aplikacji: ♥ w prawym górnym rogu). Krypto poniżej: wysyłaj tylko w podanej sieci. Prezenty, Ko-fi, Patreon i cele: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Pierwsze kroki

- [Pierwsze kroki](../guides/01-start.pl.md)
- [Codzienne kopie i przywracanie](../guides/02-everyday.pl.md)
- [Cele i sparowane konsole](../guides/03-destinations.pl.md)
- [Gry i transfery](../guides/04-transfers.pl.md)
- [Emulatory i ROM-y](../guides/05-emulators.pl.md)
- [Ustawienia i aktualizacje](../guides/06-settings.pl.md)
- [Rozwiązywanie problemów](../guides/07-troubleshooting.pl.md)
- [Dla programistów](../guides/08-developers.pl.md)
- [Projekt i wsparcie](../guides/09-project.pl.md)
