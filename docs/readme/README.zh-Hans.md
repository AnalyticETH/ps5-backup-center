<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- 备份：新增“完整备份”卡片（最新存档、备份、恢复、计划、按主机分的存档）；回收站移到 ≡ 操作。
- 完整备份：勾选游戏即包含所有游戏（内部、外接磁盘、主机安装、.pkg 安装包），显示真实总量。
- 传输 › 完整备份 › 恢复：选择一个完整备份（磁盘、NAS），查看其报告——“如果你的 SSD 完好”和“如果你的 SSD 丢失”——再看一份不做任何改动、逐类与主机比较的计划。
- 按安全顺序恢复（设置、存档、应用、游戏、截图）：主机上更新的文件会保留，被替换的内容先另存，游戏进行中绝不执行。账号和系统：稍后提供引导。
- 完整备份 › 恢复：存档通过经验证的导入逐个恢复（游戏关闭、安全副本、最终检查）到所选用户；来自另一台 PS5 时，备份中的每个用户都会关联到本机用户（电视上用 Options，网页上用菜单），并重新签名。
- 恢复：“校验存档”会重新读取完整备份的每个文件（清单中的指纹），并在恢复任何内容之前列出缺失或损坏的文件。
- 完整备份：Backup Center 的设置（计划、模拟器、同步偏好、不含密码的设备）保存在存档中；恢复时缺少的计划会回来，并列出需重新连接的设备。
- 完整备份 › 报告 › 自己动手：按顺序列出恢复清单（主机名称、启动、账号 ID、应用、存档、连接、远程游玩、设备、Sony 备份），每一步都在主机上核实。
- 计划：“每次游玩后”会在关闭游戏 1 分钟后，把该游戏的存档备份到计划的目标位置。
- Sony 备份：可复制到内部存储、另一个 U 盘、NAS、云或另一台 PS5，恢复时再放回 U 盘。
- 开始 › Sony 备份到 U 盘：引导至 Sony 界面，返回时识别新备份，确认后经校验复制到 NAS 或云端。
- 完整备份 › 报告 › 奖杯：引导式恢复，可选来源和目标用户，事先复制并可撤销；来自另一台 PS5 时仅限同一账号。
- 传输：默认简单模式（复制或移动）；压缩、同步、完整备份和文件在 ≡ 操作 › 专家模式 中。
- “进行中的传输”变成管理器：进行中、等待中、已完成、失败；暂停、继续、“移到最前”、全部暂停。
- 传输 › .pkg 包：主机安装的游戏现在会显示，可复制、移动（确认一次）和卸载；也可从游戏卡片操作（△ › 发送到… / 卸载）。
- 传输：从一个 NAS 到另一个，通过“文件”（经校验的复制）。
- 回收站：“全部放回”可一次恢复同一天放入的所有内容。
- 发往 NAS 时，小文件通过三个连接并行发送：完整备份更快。
- 远程 PS5：PS5 自己在路由器上打开端口（UPnP、NAT-PMP），并说明是什么在阻挡。
- 新设备：通过 SFTP 连接 NAS（密码或密钥；每次连接都会校验 NAS 的密钥）以及通过 NFS 连接（自动找到共享），电视与网页均可用。
- 向好友发送存档或游戏，始终要在对方电视上“接受”之后：对方的存档会先备份，给出的访问权限只用于这次发送。
- PS4 存档：像 PS5 存档一样恢复到主机（存档镜像及其密钥），可从副本或完整备份恢复，同样先做安全副本并校验。
- 首次安装时显示四个界面：欢迎、要点、姊妹应用、手机。更新后绝不显示。
- 设置：11 个分类，名称和顺序与 PS5 Center 相同；每项设置都保留位置，□（网页上为药丸按钮）在分类的各部分之间切换。
- 通知：每条都可标记为已读或删除；最新的在最上面；“全部标记为已读”。
- PS5 Center：管理所有主机的姊妹应用。它与 Backup Center 共用引擎，拥有自己的网页（端口 52372），并可从 Backup Center 安装。

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — 主屏幕" width="88%">
</p>

[开始使用](../guides/01-start.zh-Hans.md) · [媒体](../media.md)

# PS5 Backup Center

**下载、安装和传输游戏。** 从本地网络中已配对的 PS5 接收游戏。通过电视或浏览器，在 PS5、USB 驱动器、NAS 和云存储之间备份、比较、同步和恢复存档。管理 PS5 应用、DLC 以及 Switch 和兼容模拟器的存档。

[新功能 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**你的游戏收藏。你的游戏进度。你的备份。**

找出需要备份的内容，比较已有副本，并安排设备之间的数据交换。PS5 Backup Center 在电视与浏览器中整合内容清单、备份、同步和传输。

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**关注我们** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

自由软件，无需订阅。

## 你可以做什么

- 浏览游戏、应用和 ROM；选择完整内容、游戏存档、即时存档或受支持的设置。
- 比较保存的副本、管理版本，并创建可选轮换的定时计划。
- 电视应用关闭后，引擎继续运行，你仍可在浏览器中跟踪任务。

## 游戏库 · 同步

保存的备份副本与当前使用的游戏存档不同。选择在两台 PS5 之间或与 NAS 保持一致的副本。本地用户 ID 可能不同，因此必须确认目标账户。Switch ↔ Eden / ProsperoEden 在 Switch 端使用 JKSV 和 ftpd。应用与受支持的设置有各自的比较规则。完整游戏通过“传输”处理。

## 3.0 新功能

- 在设备页面添加NAS或主机，保存前核对身份。NAS需选择支持的协议、测试连接并选定文件夹。两台PS5之间确认配对码；Switch需准备ftpd和JKSV导出。支持FTP / FTPS、SMB和WebDAV。“用途”决定NAS用于存档、同步还是两者兼用。
- 如需使用云，打开设备 › 云：选择S3服务（Amazon S3、Backblaze B2、Wasabi、Cloudflare R2、Scaleway、OVHcloud、Synology C2…）并输入其密钥——二维码会在手机上打开同一表单，方便粘贴——或用你的账户使用pCloud、Koofr、Nextcloud。 在手机上连接 Google Drive 和个人 OneDrive。开发期间 Dropbox 注册名额有限。
- 完整的屏幕键盘.

## 2.98 新功能

- **另一台 PS5 的游戏库**：在这里浏览它的游戏、应用和存档（电视和网页），并远程备份。
- **文件**：在本机 PS5、USB、NAS、Switch 和另一台 PS5 之间复制、移动或删除任意文件；删除需要多次确认。
- **卸载游戏**，在本机或另一台 PS5 上；会先备份存档。
- 除 FTP/FTPS 外支持 **SMB 2/3**（Windows、Synology、QNAP）；**Églantine**（Switch 2）；在应用内重启主机。
- 可选的加密**互联网连接**，连接不在家中的 PS5（端口 52373）；局域网使用端口 52370。

## 安装

1. 从[最新版本](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest)下载 `PPSA99950.zip`，并核对 SHA-256（`SHA256SUMS`）。
2. 解压后将 `PPSA99950` 文件夹复制到主机的 `/data/homebrew/`（FTP 或 USB）。
3. 从你的自制软件启动器打开 **PS5 Backup Center**：应用会自行启动引擎。可选：版本附带的 `…-engine.elf` 可通过 ELF 加载器（端口 9021）单独启动引擎。

应用会自动在本仓库查找新版本，在主页提示并可安装，也可退回上一版本。

## TV / Web

- **首页**
- **游戏库**
- **游戏进度**
- **存档**
- **同步**
- **传输**
- **设备**
- **任务**
- **设置**

## 设置

可选择19种语言与八种主题。界面音效、背景音乐和音量分别控制。更改关联前检查来源、忽略项目、用户与设备。更新说明可重新阅读各版本变更，致谢包含组件作者、许可证和来源。

## 其他项目

PS5 Center 是范围更广的未来项目，具体方向和路线图将共同完善；它不局限于游戏与应用管理，目前尚未开发。PS5 Connector 探索通过连接器及现有方案扩展主机能力。NAS、共享和 USB 只是示例，并非固定范围。目前未公布原型或日期。

## 支持项目

PS5 Backup Center 免费，并将一直免费。如果它帮到了你，可以支持它的开发（应用内：右上角的 ♥）。加密货币见下表：只在标明的网络上发送。礼物、Ko-fi、Patreon 和项目目标：[Support the developer](../../README.md#support-the-developer)。

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## 开始使用

- [开始使用](../guides/01-start.zh-Hans.md)
- [日常备份与恢复](../guides/02-everyday.zh-Hans.md)
- [目标位置与已配对主机](../guides/03-destinations.zh-Hans.md)
- [游戏与传输](../guides/04-transfers.zh-Hans.md)
- [模拟器与ROM](../guides/05-emulators.zh-Hans.md)
- [设置与更新](../guides/06-settings.zh-Hans.md)
- [故障排查](../guides/07-troubleshooting.zh-Hans.md)
- [开发者指南](../guides/08-developers.zh-Hans.md)
- [项目与支持](../guides/09-project.zh-Hans.md)
