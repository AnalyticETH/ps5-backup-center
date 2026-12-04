<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Backup: una scheda Backup completo (ultimo archivio, Esegui backup, Ripristina, piano, archivi per console); il Cestino passa in ≡ Azioni.
- Backup completo: spuntare i giochi prende tutti i giochi (interna, dischi esterni, installati dalla console, pacchetti .pkg), con il totale reale.
- Trasferimenti › Backup completo › Ripristina: scegli un backup completo (dischi, NAS), guarda il resoconto — «se il tuo SSD è intatto» e «se il tuo SSD è perso» — poi un piano che confronta ogni categoria con la console senza toccare nulla.
- Ripristino in un ordine sicuro (impostazioni, salvataggi, app, giochi, catture): un file più recente sulla console viene conservato, ciò che viene sostituito è prima messo da parte, mai durante una partita. Account e sistema: guidati più avanti.
- Backup completo › Ripristina: i salvataggi vengono rimessi uno per uno con l'importazione verificata (gioco chiuso, copia di sicurezza, controllo finale), sul profilo scelto; da un'altra PS5, ogni profilo del backup viene associato a un profilo di qui (Options sulla TV, menu sul web), con nuova firma.
- Ripristina: «Verifica l'archivio» rilegge ogni file di un backup completo (impronte del manifesto) e indica i file mancanti o danneggiati, prima di ripristinare qualsiasi cosa.
- Backup completo: le impostazioni di Backup Center (piani, emulatori, preferenze di sincronizzazione, dispositivi senza password) sono nell'archivio; al ripristino tornano i piani mancanti e vengono indicati i dispositivi da ricollegare.
- Backup completo › resoconto › Da fare tu: l'elenco di ripresa, in ordine (nome della console, avvio, identificativi, app, salvataggi, connessioni, Riproduzione remota, dispositivi, backup Sony), ogni passo verificato sulla console.
- Piani: «Dopo ogni partita» salva la partita del gioco appena chiuso, 1 min dopo, nella destinazione del piano.
- Backup Sony: copiato sulla memoria interna, un'altra chiavetta, un NAS, un cloud o l'altra PS5, poi rimesso su una chiavetta USB per ripristinare.
- Inizia › Backup Sony su chiavetta USB: guida fino alla schermata di Sony, nuovo backup riconosciuto al ritorno, conferma, poi copia verificata sul NAS o su un cloud.
- Backup completo › resoconto › Trofei: ripristino guidato, profilo di origine e di destinazione a scelta, copia prima e annullamento; da un'altra PS5 solo con lo stesso account.
- Trasferimenti: modalità semplice di default (Copia o Sposta); ≡ Azioni › Modalità esperto per Comprimi, Sincronizza, il backup completo e i file.
- Trasferimenti in corso diventa un gestore: In corso, In attesa, Completati, Non riusciti; pausa, ripresa, «Passa per primo», metti tutto in pausa.
- Trasferimenti › Pacchetti .pkg: i giochi installati dalla console compaiono, si copiano, si spostano (una conferma) e si disinstallano; anche dalla scheda del gioco (Triangolo › Invia a… / Disinstalla).
- Trasferimenti: da un NAS all'altro, tramite File (copia verificata).
- Cestino: «Ripristina tutto» riporta indietro in una volta tutto ciò che vi è finito nello stesso giorno.
- Verso un NAS, i file piccoli passano da tre connessioni in parallelo: un backup completo va più veloce.
- PS5 a distanza: la PS5 apre da sola la sua porta sul router (UPnP, NAT-PMP) e dice cosa blocca.
- Nuovi dispositivi: NAS via SFTP (password o chiave; la chiave del NAS è verificata a ogni connessione) e via NFS (condivisione trovata da sola), su TV e web.
- Invia un salvataggio o un gioco a un amico, sempre dopo «Accetta» sulla sua TV: il suo salvataggio viene copiato prima, e l'accesso dato serve solo a quell'invio.
- Salvataggi PS4: vengono rimessi sulla console come quelli PS5 (immagine e chiave del salvataggio), da una copia o da un backup completo, con la stessa copia di sicurezza e la stessa verifica.
- Alla prima installazione, quattro schermate: Benvenuto, L'essenziale, L'app gemella, Telefono. Mai dopo un aggiornamento.
- Impostazioni: 11 voci con i nomi e l'ordine di PS5 Center; ogni impostazione resta al suo posto, □ (o le pillole sul web) passa da una parte all'altra di una voce.
- Notifiche: ognuna si segna come vista o si elimina; le più recenti in alto; «Segna tutto come visto».
- PS5 Center, l'app sorella per gestire tutte le tue console: condivide il motore di Backup Center, ha la sua pagina web (porta 52372) e si installa da Backup Center.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Schermata iniziale" width="88%">
</p>

[Primi passi](../guides/01-start.it.md) · [Media](../media.md)

# PS5 Backup Center

**Scarica, installa e trasferisci i tuoi giochi.** Ricevi giochi da una PS5 abbinata sulla rete locale. Esegui il backup, confronta, sincronizza e ripristina i salvataggi tra PS5, unità USB, NAS e cloud, dalla TV o dal browser. Gestisci app e DLC PS5 e i salvataggi di Switch ed emulatori compatibili.

[Novità 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**La tua collezione. Le tue partite. I tuoi backup.**

Individua cosa richiede un backup, confronta le copie esistenti e organizza gli scambi tra dispositivi. PS5 Backup Center riunisce inventario, backup, sincronizzazione e trasferimenti sulla TV e nel browser.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Seguici** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Software libero. Senza abbonamento.

## Cosa puoi fare

- Esplorare giochi, app e ROM; scegliere contenuto completo, salvataggi, stati o impostazioni supportate.
- Confrontare copie archiviate, gestire versioni e programmare piani con rotazione facoltativa.
- Seguire le attività nel browser mentre il motore continua dopo la chiusura dell’app TV.

## Libreria · Sincro

Le copie archiviate e i salvataggi attivi sono distinti. Scegli le copie da mantenere tra PS5 o con un NAS. Gli ID locali possono differire: conta l’account di destinazione. Switch ↔ Eden / ProsperoEden usa JKSV e ftpd sulla Switch. App e impostazioni supportate hanno regole proprie. I giochi completi passano da Trasferimenti.

## Novità nella 3.0

- Aggiungi NAS o console nei dispositivi e controlla l’identità prima di salvare. Per il NAS scegli il protocollo supportato, prova la connessione e seleziona la cartella. Fra PS5 conferma il codice di associazione; per Switch prepara ftpd e un’esportazione JKSV. FTP / FTPS, SMB e WebDAV sono supportati. «Usato per» sceglie se il NAS ospita salvataggi, sincro o entrambi.
- Per il cloud, apri Dispositivi › Cloud: scegli un servizio S3 (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) e inserisci le sue chiavi — il codice QR apre lo stesso modulo sul tuo telefono per incollarle — oppure pCloud, Koofr, Nextcloud con il tuo account. Collega Google Drive e OneDrive personale dal telefono. L’accesso a Dropbox è limitato durante lo sviluppo.
- Tastiera completa su schermo.

## Novità della 2.98

- **La libreria dell'altra PS5**: sfoglia da qui i suoi giochi, app e salvataggi (TV e web) e fai il backup a distanza.
- **File**: copia, sposta o elimina qualsiasi file tra questa PS5, USB, il NAS, una Switch e l'altra PS5; l'eliminazione chiede più conferme.
- **Disinstallare un gioco**, qui o sull'altra PS5; i salvataggi vengono copiati prima.
- **SMB 2/3** (Windows, Synology, QNAP) oltre a FTP/FTPS; **Églantine** (Switch 2); riavviare la console dall'app.
- **Collegamento via Internet** facoltativo e cifrato con una PS5 lontana da casa (porta 52373); in rete locale, porta 52370.

## Installazione

1. Scarica `PPSA99950.zip` dall'[ultima versione](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) e verifica lo SHA-256 (`SHA256SUMS`).
2. Estrailo e copia la cartella `PPSA99950` in `/data/homebrew/` sulla console (FTP o USB).
3. Apri **PS5 Backup Center** dal tuo launcher di homebrew: l'app avvia da sola il suo motore. Facoltativo: il `…-engine.elf` della versione avvia solo il motore da un loader ELF (porta 9021).

L'app cerca da sola le nuove versioni in questo repository, le segnala nella Home e può installarle, con ritorno alla versione precedente.

## TV / Web

- **Home**
- **Libreria**
- **Progressi**
- **Salvataggi**
- **Sincro**
- **Trasferimenti**
- **Dispositivi**
- **Attività**
- **Impostazioni**

## Impostazioni

Scegli tra 19 lingue e otto temi. Suoni, musica di sottofondo e volume sono separati. Controlla fonti, elementi ignorati, utenti e dispositivi prima di cambiare associazioni. Le novità permettono di rileggere i cambiamenti. I riconoscimenti includono autori, licenze e fonti dei componenti.

## Gli altri progetti

PS5 Center è un progetto futuro più ampio, con ambito e roadmap da definire insieme; non si limita alla gestione di giochi e app e non è ancora sviluppato. PS5 Connector esplora come estendere le capacità delle console con connettori e soluzioni esistenti. NAS, condivisioni e USB sono esempi, non un ambito fisso. Nessun prototipo o data annunciati.

## Sostieni

PS5 Backup Center è gratuito e lo resterà. Se l'app ti aiuta, puoi sostenerne lo sviluppo (nell'app: il ♥ in alto a destra). Cripto qui sotto: invia solo sulla rete indicata. Regali, Ko-fi, Patreon e obiettivi: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Primi passi

- [Primi passi](../guides/01-start.it.md)
- [Backup e ripristino quotidiani](../guides/02-everyday.it.md)
- [Destinazioni e console associate](../guides/03-destinations.it.md)
- [Giochi e trasferimenti](../guides/04-transfers.it.md)
- [Emulatori e ROM](../guides/05-emulators.it.md)
- [Impostazioni e aggiornamenti](../guides/06-settings.it.md)
- [Risolvere problemi](../guides/07-troubleshooting.it.md)
- [Per sviluppatori](../guides/08-developers.it.md)
- [Progetto e sostegno](../guides/09-project.it.md)
