<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Sicherungen: eine Karte Komplettsicherung (letztes Archiv, Sichern, Zurückspielen, Plan, Archive je Konsole); der Papierkorb wandert nach ≡ Aktionen.
- Komplettsicherung: Spiele ankreuzen nimmt alle Spiele (intern, externe Laufwerke, von der Konsole installiert, .pkg-Pakete), mit der echten Summe.
- Übertragungen › Komplettsicherung › Wiederherstellen: eine Komplettsicherung wählen (Laufwerke, NAS), ihren Bericht sehen – „wenn Ihre SSD intakt ist“ und „wenn Ihre SSD verloren ist“ –, dann einen Plan, der jede Kategorie mit der Konsole vergleicht, ohne etwas zu ändern.
- Wiederherstellung in sicherer Reihenfolge (Einstellungen, Spielstände, Apps, Spiele, Aufnahmen): Eine neuere Datei auf der Konsole bleibt, Ersetztes wird zuerst beiseitegelegt, nie während eines Spiels. Konten und System: später geführt.
- Komplettsicherung › Wiederherstellen: Spielstände werden einzeln über den geprüften Import zurückgespielt (Spiel geschlossen, Sicherheitskopie, Schlussprüfung), auf das gewählte Profil; von einer anderen PS5 wird jedes Profil der Sicherung einem Profil hier zugeordnet (Options am TV, Menüs im Web), mit neuer Signatur.
- Wiederherstellen: „Archiv prüfen“ liest jede Datei einer Komplettsicherung erneut (Prüfsummen des Manifests) und nennt fehlende oder beschädigte Dateien, bevor etwas wiederhergestellt wird.
- Komplettsicherung: Die Backup-Center-Einstellungen (Pläne, Emulatoren, Sync-Einstellungen, Geräte ohne Passwörter) sind im Archiv; beim Wiederherstellen kommen fehlende Pläne zurück und neu zu verbindende Geräte werden genannt.
- Komplettsicherung › Bericht › Selbst erledigen: die Wiederaufnahmeliste der Reihe nach (Konsolenname, Start, Konto-IDs, Apps, Spielstände, Verbindungen, Remote Play, Geräte, Sony-Sicherung), jeder Schritt auf der Konsole geprüft.
- Pläne: „Nach jeder Partie“ sichert den Spielstand des gerade geschlossenen Spiels 1 Min. später am Ziel des Plans.
- Sony-Sicherung: kopiert auf den internen Speicher, einen anderen Stick, ein NAS, eine Cloud oder die andere PS5, dann zum Wiederherstellen zurück auf einen USB-Stick.
- Los geht's › Sony-Sicherung auf USB-Stick: Anleitung bis zum Sony-Bildschirm, neue Sicherung bei der Rückkehr erkannt, Bestätigung, dann geprüfte Kopie auf das NAS oder in eine Cloud.
- Komplettsicherung › Bericht › Trophäen: geführte Rückgabe, Ursprungs- und Zielprofil wählbar, Kopie vorher und Rückgängig; von einer anderen PS5 nur mit demselben Konto.
- Übertragungen: standardmäßig einfacher Modus (Kopieren oder Verschieben); ≡ Aktionen › Expertenmodus für Komprimieren, Synchronisieren, Komplettsicherung und Dateien.
- Laufende Übertragungen wird zur Verwaltung: Läuft, Wartend, Fertig, Fehlgeschlagen; Pause, Fortsetzen, „Als Nächstes“, alle pausieren.
- Übertragungen › .pkg-Pakete: von der Konsole installierte Spiele erscheinen, lassen sich kopieren, verschieben (eine Bestätigung) und deinstallieren; auch aus der Spielkarte (Dreieck › Senden an… / Deinstallieren).
- Übertragungen: von einem NAS zum anderen, über Dateien (geprüfte Kopie).
- Papierkorb: „Alles zurücklegen“ holt alles auf einmal zurück, was am selben Tag dort gelandet ist.
- Zu einem NAS gehen kleine Dateien über drei Verbindungen gleichzeitig: eine Komplettsicherung läuft schneller.
- PS5 aus der Ferne: Die PS5 öffnet ihren Port am Router selbst (UPnP, NAT-PMP) und sagt, was blockiert.
- Neue Geräte: NAS per SFTP (Passwort oder Schlüssel; der Schlüssel des NAS wird bei jeder Verbindung geprüft) und per NFS (Freigabe wird automatisch gefunden), auf TV und Web.
- Senden Sie einen Spielstand oder ein Spiel an einen Freund, immer erst nach „Annehmen“ auf seinem Fernseher: Sein Spielstand wird zuerst gesichert, und der gewährte Zugriff dient nur dieser Sendung.
- PS4-Spielstände: Sie werden wie PS5-Spielstände auf die Konsole zurückgespielt (Abbild und Schlüssel des Spielstands), aus einer Kopie oder aus einer vollständigen Sicherung, mit derselben Sicherheitskopie und derselben Prüfung.
- Bei der ersten Installation vier Bildschirme: Willkommen, Das Wichtigste, Die Schwester-App, Telefon. Nie nach einem Update.
- Einstellungen: 11 Rubriken mit den Namen und der Reihenfolge von PS5 Center; jede Einstellung behält ihren Platz, □ (oder die Pillen im Web) wechselt zwischen den Teilen einer Rubrik.
- Benachrichtigungen: jede lässt sich als gesehen markieren oder löschen; die neuesten oben; „Alle als gesehen markieren“.
- PS5 Center, die Schwester-App zur Verwaltung all Ihrer Konsolen: Sie teilt die Engine von Backup Center, hat eine eigene Webseite (Port 52372) und wird aus Backup Center installiert.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Startbildschirm" width="88%">
</p>

[Erste Schritte](../guides/01-start.de.md) · [Medien](../media.md)

# PS5 Backup Center

**Lade deine Spiele herunter, installiere und übertrage sie.** Empfange Spiele von einer gekoppelten PS5 im lokalen Netzwerk. Sichere, vergleiche, synchronisiere und stelle Spielstände auf PS5-Konsolen, USB-Laufwerken, NAS und Cloud-Speichern über den Fernseher oder Browser wieder her. Verwalte PS5-Apps, DLCs und Spielstände von Switch und kompatiblen Emulatoren.

[Neuerungen 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**Deine Sammlung. Dein Spielfortschritt. Deine Backups.**

Erkenne, was gesichert werden sollte, vergleiche vorhandene Kopien und organisiere den Austausch zwischen Geräten. PS5 Backup Center verbindet Inventar, Backups, Synchronisierung und Übertragungen am Fernseher und im Browser.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Folge uns** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Freie Software. Ohne Abonnement.

## Das kannst du tun

- Spiele, Apps und ROMs durchsuchen; vollständige Inhalte, Spielstände, Speicherzustände oder unterstützte Einstellungen auswählen.
- Gesicherte Kopien vergleichen, Versionen verwalten und Pläne mit optionaler Aufbewahrungsrotation erstellen.
- Aufgaben im Browser verfolgen, während die Engine nach dem Schließen der TV-App weiterläuft.

## Bibliothek · Sync

Gesicherte Kopien und aktive Spielstände sind verschieden. Wähle Kopien zwischen PS5-Konsolen oder einem NAS. Lokale Benutzer-IDs können sich unterscheiden: Das Zielkonto ist wichtig. Switch ↔ Eden / ProsperoEden verwendet JKSV und ftpd auf der Switch. Apps und unterstützte Einstellungen haben eigene Regeln. Ganze Spiele gehören zu Übertragungen.

## Neu in 3.0

- Füge NAS oder Konsole bei den Geräten hinzu und prüfe die Identität vor dem Speichern. Wähle beim NAS ein unterstütztes Protokoll, teste die Verbindung und den Zielordner. Bestätige zwischen PS5 den Kopplungscode; bereite bei Switch ftpd und einen JKSV-Export vor. FTP / FTPS, SMB und WebDAV werden unterstützt. „Verwendet für“ legt fest, ob das NAS Spielstände, Sync oder beides aufnimmt.
- Für die Cloud öffne Geräte › Cloud: Wähle einen S3-Dienst (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) und gib seine Schlüssel ein – der QR-Code öffnet dasselbe Formular auf deinem Handy, damit du sie dort einfügen kannst – oder pCloud, Koofr, Nextcloud mit deinem Konto. Verbinde Google Drive und ein persönliches OneDrive-Konto vom Handy aus. Die Dropbox-Anmeldung ist während der Entwicklung begrenzt.
- Vollständige Bildschirmtastatur.

## Neu in 2.98

- **Die Bibliothek der anderen PS5**: ihre Spiele, Apps und Spielstände von hier aus durchsuchen (TV und Web) und aus der Ferne sichern.
- **Dateien**: beliebige Dateien zwischen dieser PS5, USB, dem NAS, einer Switch und der anderen PS5 kopieren, verschieben oder löschen; Löschen verlangt mehrere Bestätigungen.
- **Spiel deinstallieren**, hier oder auf der anderen PS5; die Spielstände werden vorher gesichert.
- **SMB 2/3** (Windows, Synology, QNAP) zusätzlich zu FTP/FTPS; **Églantine** (Switch 2); Konsole aus der App neu starten.
- Optionale, verschlüsselte **Internetverbindung** zu einer PS5 außer Haus (Port 52373); im lokalen Netz Port 52370.

## Installation

1. `PPSA99950.zip` aus der [neuesten Version](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) herunterladen und die SHA-256 prüfen (`SHA256SUMS`).
2. Entpacken und den Ordner `PPSA99950` nach `/data/homebrew/` auf der Konsole kopieren (FTP oder USB).
3. **PS5 Backup Center** über deinen Homebrew-Launcher öffnen: Die App startet ihre Engine selbst. Optional: die `…-engine.elf` der Version startet nur die Engine über einen ELF-Loader (Port 9021).

Die App sucht selbst nach neuen Versionen in diesem Repository, zeigt sie auf dem Start an und kann sie installieren, mit Rückkehr zur vorherigen Version.

## TV / Web

- **Start**
- **Bibliothek**
- **Spielfortschritt**
- **Spielstände**
- **Sync**
- **Übertragungen**
- **Geräte**
- **Aufgaben**
- **Einstellungen**

## Einstellungen

Wähle aus 19 Sprachen und acht Designs. Töne, Hintergrundmusik und Lautstärke sind getrennte Einstellungen. Prüfe Quellen, ignorierte Elemente, Benutzer und Geräte vor geänderten Zuordnungen. Unter Neuigkeiten kannst du Änderungen nachlesen. Die Danksagungen nennen Autoren, Lizenzen und Quellen der Komponenten.

## Weitere Projekte

PS5 Center ist ein umfassenderes Zukunftsprojekt, dessen Umfang und Roadmap gemeinsam erarbeitet werden. Es ist nicht auf die Verwaltung von Spielen und Apps beschränkt und noch nicht entwickelt. PS5 Connector untersucht die Erweiterung von Konsolen durch Konnektoren und bestehende Lösungen. NAS, Freigaben und USB sind Beispiele, kein festgelegter Umfang. Prototyp und Termin sind nicht angekündigt.

## Unterstützen

PS5 Backup Center ist kostenlos und bleibt es. Wenn dir die App hilft, kannst du die Entwicklung unterstützen (in der App: das ♥ oben rechts). Krypto unten — sende nur über das angegebene Netzwerk. Geschenke, Ko-fi, Patreon und Projektziele: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Erste Schritte

- [Erste Schritte](../guides/01-start.de.md)
- [Sichern und Wiederherstellen im Alltag](../guides/02-everyday.de.md)
- [Ziele und gekoppelte Konsolen](../guides/03-destinations.de.md)
- [Spiele und Übertragungen](../guides/04-transfers.de.md)
- [Emulatoren und ROMs](../guides/05-emulators.de.md)
- [Einstellungen und Updates](../guides/06-settings.de.md)
- [Probleme lösen](../guides/07-troubleshooting.de.md)
- [Für Entwickler](../guides/08-developers.de.md)
- [Projekt und Unterstützung](../guides/09-project.de.md)
