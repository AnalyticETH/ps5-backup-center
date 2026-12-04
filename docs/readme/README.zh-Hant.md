<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- 備份：新增「完整備份」卡片（最新封存、備份、還原、計畫、依主機分的封存）；資源回收筒移到 ≡ 動作。
- 完整備份：勾選遊戲即包含所有遊戲（內部、外接磁碟、主機安裝、.pkg 安裝包），顯示真實總量。
- 傳輸 › 完整備份 › 還原：選擇一個完整備份（磁碟、NAS），查看其報告——「如果你的 SSD 完好」與「如果你的 SSD 遺失」——再看一份不做任何變更、逐類與主機比較的計畫。
- 依安全順序還原（設定、存檔、應用程式、遊戲、擷取畫面）：主機上較新的檔案會保留，被取代的內容先另存，遊戲進行中絕不執行。帳號與系統：稍後提供引導。
- 完整備份 › 還原：存檔透過經驗證的匯入逐一還原（遊戲關閉、安全副本、最終檢查）到所選使用者；來自另一台 PS5 時，備份中的每個使用者都會對應到本機使用者（電視上用 Options，網頁上用選單），並重新簽署。
- 還原：「校驗封存」會重新讀取完整備份的每個檔案（清單中的指紋），並在還原任何內容之前列出缺失或損壞的檔案。
- 完整備份：Backup Center 的設定（計畫、模擬器、同步偏好、不含密碼的裝置）儲存在封存中；還原時缺少的計畫會回來，並列出需重新連線的裝置。
- 完整備份 › 報告 › 自己動手：依序列出復原清單（主機名稱、啟動、帳號 ID、應用程式、存檔、連線、遙控遊玩、裝置、Sony 備份），每一步都在主機上核實。
- 計畫：「每次遊玩後」會在關閉遊戲 1 分鐘後，把該遊戲的存檔備份到計畫的目標位置。
- Sony 備份：可複製到內部儲存、另一個隨身碟、NAS、雲端或另一台 PS5，復原時再放回 USB 隨身碟。
- 開始 › Sony 備份到 USB 隨身碟：引導至 Sony 畫面，返回時辨識新備份，確認後經驗證複製到 NAS 或雲端。
- 完整備份 › 報告 › 獎盃：引導式復原，可選來源與目標使用者，事先複製並可復原；來自另一台 PS5 時僅限同一帳號。
- 傳輸：預設為簡單模式（複製或移動）；壓縮、同步、完整備份和檔案在 ≡ 動作 › 專家模式 中。
- 「進行中的傳輸」變成管理員：進行中、等待中、已完成、失敗；暫停、繼續、「移到最前」、全部暫停。
- 傳輸 › .pkg 套件：主機安裝的遊戲現在會顯示，可複製、移動（確認一次）和解除安裝；也可從遊戲卡片操作（△ › 傳送到… / 解除安裝）。
- 傳輸：從一個 NAS 到另一個，透過「檔案」（經驗證的複製）。
- 資源回收筒：「全部放回」可一次復原同一天放入的所有內容。
- 傳到 NAS 時，小檔案透過三個連線並行傳送：完整備份更快。
- 遠端 PS5：PS5 自己在路由器上開啟連接埠（UPnP、NAT-PMP），並說明是什麼在阻擋。
- 新裝置：透過 SFTP 連接 NAS（密碼或金鑰；每次連線都會檢查 NAS 的金鑰）以及透過 NFS 連接（自動找到共用），電視與網頁皆可使用。
- 傳送存檔或遊戲給好友，一律要在對方電視上「接受」之後：對方的存檔會先備份，給予的存取權限只用於這次傳送。
- PS4 存檔：像 PS5 存檔一樣還原到主機（存檔映像及其金鑰），可從副本或完整備份還原，同樣先做安全副本並驗證。
- 首次安裝時顯示四個畫面：歡迎、重點、姊妹應用程式、手機。更新後絕不顯示。
- 設定：11 個分類，名稱和順序與 PS5 Center 相同；每項設定都保留位置，□（網頁上為藥丸按鈕）在分類的各部分之間切換。
- 通知：每條都可標示為已讀或刪除；最新的在最上面；「全部標示為已讀」。
- PS5 Center：管理所有主機的姊妹應用程式。它與 Backup Center 共用引擎，擁有自己的網頁（連接埠 52372），並可從 Backup Center 安裝。

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — 主畫面" width="88%">
</p>

[開始使用](../guides/01-start.zh-Hant.md) · [媒體](../media.md)

# PS5 Backup Center

**下載、安裝及傳輸遊戲。** 從區域網路中已配對的 PS5 接收遊戲。透過電視或瀏覽器，在 PS5、USB 磁碟、NAS 與雲端儲存空間之間備份、比較、同步及還原存檔。管理 PS5 應用程式、DLC，以及 Switch 與相容模擬器的存檔。

[新功能 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**你的遊戲收藏。你的遊戲進度。你的備份。**

找出需要備份的內容，比較現有副本，並安排裝置之間的資料交換。PS5 Backup Center 在電視與瀏覽器中整合內容清單、備份、同步和傳輸。

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**追蹤我們** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

自由軟體，無需訂閱。

## 你可以做什麼

- 瀏覽遊戲、應用程式和 ROM；選擇完整內容、遊戲存檔、即時存檔或支援的設定。
- 比較保存的副本、管理版本，並建立可選輪替的排程計畫。
- 電視應用程式關閉後，引擎持續運作，仍可在瀏覽器中追蹤工作。

## 遊戲庫 · 同步

保存的備份副本與目前使用的遊戲存檔不同。選擇在兩台 PS5 之間或與 NAS 保持一致的副本。本機使用者 ID 可能不同，因此必須確認目標帳號。Switch ↔ Eden / ProsperoEden 在 Switch 端使用 JKSV 和 ftpd。應用程式與支援的設定有各自的比較規則。完整遊戲透過「傳輸」處理。

## 3.0 新功能

- 在裝置頁面新增NAS或主機，儲存前核對身分。NAS需選擇支援的協定、測試連線並選定資料夾。兩台PS5之間確認配對碼；Switch需準備ftpd和JKSV匯出。支援FTP / FTPS、SMB和WebDAV。「用途」決定NAS用於存檔、同步或兩者兼用。
- 如需使用雲端，開啟裝置 › 雲端：選擇S3服務（Amazon S3、Backblaze B2、Wasabi、Cloudflare R2、Scaleway、OVHcloud、Synology C2…）並輸入其金鑰——QR碼會在手機上開啟同一表單，方便貼上——或以你的帳號使用pCloud、Koofr、Nextcloud。 在手機上連接 Google Drive 和個人 OneDrive。開發期間 Dropbox 註冊名額有限。
- 完整的螢幕鍵盤.

## 2.98 新功能

- **另一台 PS5 的遊戲庫**：在這裡瀏覽它的遊戲、應用程式和存檔（電視與網頁），並遠端備份。
- **檔案**：在本機 PS5、USB、NAS、Switch 與另一台 PS5 之間複製、移動或刪除任何檔案；刪除需多次確認。
- **解除安裝遊戲**，在本機或另一台 PS5 上；會先備份存檔。
- 除 FTP/FTPS 外支援 **SMB 2/3**（Windows、Synology、QNAP）；**Églantine**（Switch 2）；從應用程式重新啟動主機。
- 可選的加密**網際網路連線**，連到不在家中的 PS5（連接埠 52373）；區域網路使用連接埠 52370。

## 安裝

1. 從[最新版本](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest)下載 `PPSA99950.zip`，並核對 SHA-256（`SHA256SUMS`）。
2. 解壓縮後將 `PPSA99950` 資料夾複製到主機的 `/data/homebrew/`（FTP 或 USB）。
3. 從你的自製軟體啟動器開啟 **PS5 Backup Center**：應用程式會自行啟動引擎。可選：版本附帶的 `…-engine.elf` 可透過 ELF 載入器（連接埠 9021）單獨啟動引擎。

應用程式會自動在本儲存庫尋找新版本，在首頁提示並可安裝，也可退回上一版本。

## TV / Web

- **首頁**
- **遊戲庫**
- **遊戲進度**
- **存檔**
- **同步**
- **傳輸**
- **裝置**
- **工作**
- **設定**

## 設定

可選擇19種語言與八種主題。介面音效、背景音樂和音量分別控制。變更關聯前檢查來源、忽略項目、使用者與裝置。更新說明可重新閱讀各版本變更，致謝包含元件作者、授權與來源。

## 其他專案

PS5 Center 是範圍更廣的未來專案，具體方向和路線圖將共同完善；它不局限於遊戲與應用程式管理，目前尚未開發。PS5 Connector 探索透過連接器及現有方案擴展主機能力。NAS、共享和 USB 只是範例，並非固定範圍。目前未公布原型或日期。

## 支持專案

PS5 Backup Center 免費，並將一直免費。如果它幫到你，可以支持它的開發（應用程式內：右上角的 ♥）。加密貨幣見下表：只在標示的網路上傳送。禮物、Ko-fi、Patreon 與專案目標：[Support the developer](../../README.md#support-the-developer)。

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## 開始使用

- [開始使用](../guides/01-start.zh-Hant.md)
- [日常備份與還原](../guides/02-everyday.zh-Hant.md)
- [目標位置與已配對主機](../guides/03-destinations.zh-Hant.md)
- [遊戲與傳輸](../guides/04-transfers.zh-Hant.md)
- [模擬器與ROM](../guides/05-emulators.zh-Hant.md)
- [設定與更新](../guides/06-settings.zh-Hant.md)
- [疑難排解](../guides/07-troubleshooting.zh-Hant.md)
- [開發者指南](../guides/08-developers.zh-Hant.md)
- [專案與支持](../guides/09-project.zh-Hant.md)
