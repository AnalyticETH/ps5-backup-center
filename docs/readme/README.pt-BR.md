<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Backups: um cartão Backup completo (último arquivo, Fazer backup, Restaurar, plano, arquivos por console); a Lixeira passa para ≡ Ações.
- Backup completo: marcar os jogos inclui todos (interno, discos externos, instalados pelo console, pacotes .pkg), com o total real.
- Transferências › Backup completo › Restaurar: escolha um backup completo (discos, NAS), veja o relatório — “se o seu SSD estiver intacto” e “se o seu SSD for perdido” — e depois um plano que compara cada categoria com o console sem mexer em nada.
- Restauração em ordem segura (ajustes, partidas, apps, jogos, capturas): um arquivo mais recente no console é mantido, o que for substituído é guardado à parte antes, nunca durante uma partida. Contas e sistema: guiados mais tarde.
- Backup completo › Restaurar: as partidas são restauradas uma a uma pela importação verificada (jogo fechado, cópia de segurança, verificação final), no perfil escolhido; de outro PS5, cada perfil do backup é associado a um perfil daqui (Options na TV, menus na web), com nova assinatura.
- Restaurar: "Verificar o arquivo" relê cada arquivo de um backup completo (impressões do manifesto) e indica os que faltam ou estão danificados, antes de restaurar qualquer coisa.
- Backup completo: as configurações do Backup Center (planos, emuladores, preferências de sincronização, dispositivos sem as senhas) estão no arquivo; na restauração, os planos que faltam voltam e os dispositivos a reconectar são indicados.
- Backup completo › relatório › Faça você mesmo: a lista de retomada, em ordem (nome do console, inicialização, IDs de conta, apps, jogos salvos, conexões, Reprodução remota, aparelhos, backup da Sony), cada etapa verificada no console.
- Planos: «Após cada partida» faz backup do save do jogo que você acabou de fechar, 1 min depois, no destino do plano.
- Backup da Sony: copiado para o armazenamento interno, outro pendrive, um NAS, uma nuvem ou o outro PS5, e devolvido a um pendrive para restaurar.
- Começar › Backup da Sony no pendrive: guia até a tela da Sony, novo backup reconhecido na volta, confirmação e depois cópia verificada para o NAS ou uma nuvem.
- Backup completo › relatório › Troféus: restauração guiada, perfil de origem e de destino à escolha, cópia antes e desfazer; de outro PS5 só com a mesma conta.
- Transferências: modo simples por padrão (Copiar ou Mover); ≡ Ações › Modo avançado para Compactar, Sincronizar, o backup completo e os arquivos.
- Transferências em andamento vira um gerenciador: Em andamento, Na fila, Concluídas, Com falha; pausar, retomar, “Passar para o início”, pausar tudo.
- Transferências › Pacotes .pkg: os jogos instalados pelo console aparecem, podem ser copiados, movidos (uma confirmação) e desinstalados; também pela ficha do jogo (Triângulo › Enviar para… / Desinstalar).
- Transferências: de um NAS para outro, por Arquivos (cópia verificada).
- Lixeira: “Restaurar tudo” traz de volta de uma vez tudo o que foi enviado para lá no mesmo dia.
- Para um NAS, os arquivos pequenos vão por três conexões em paralelo: um backup completo fica mais rápido.
- PS5 a distância: o PS5 abre sozinho sua porta no roteador (UPnP, NAT-PMP) e diz o que está bloqueando.
- Novos dispositivos: NAS via SFTP (senha ou chave; a chave do NAS é verificada a cada conexão) e via NFS (compartilhamento encontrado sozinho), na TV e na web.
- Envie um save ou um jogo a um amigo, sempre após “Aceitar” na TV dele: o save dele é guardado antes, e o acesso dado só serve para esse envio.
- Saves de PS4: voltam ao console como os de PS5 (imagem e chave do save), de uma cópia ou de um backup completo, com a mesma cópia de segurança e a mesma verificação.
- Na primeira instalação, quatro telas: Boas-vindas, O essencial, O app irmão, Telefone. Nunca depois de uma atualização.
- Configurações: 11 seções com os nomes e a ordem do PS5 Center; cada ajuste mantém seu lugar, □ (ou as pílulas na web) passa de uma parte à outra de uma seção.
- Notificações: cada uma pode ser marcada como vista ou apagada; as mais recentes no topo; «Marcar tudo como visto».
- PS5 Center, o app irmão para gerenciar todos os seus consoles: compartilha o motor do Backup Center, tem sua própria página web (porta 52372) e é instalado pelo Backup Center.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Tela inicial" width="88%">
</p>

[Primeiros passos](../guides/01-start.pt-BR.md) · [Mídia](../media.md)

# PS5 Backup Center

**Baixe, instale e transfira seus jogos.** Receba jogos de um PS5 pareado na rede local. Faça backup, compare, sincronize e restaure seus saves entre consoles PS5, unidades USB, NAS e nuvem pela TV ou navegador. Gerencie aplicativos e DLCs de PS5 e saves de Switch e emuladores compatíveis.

[Novidades 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**Sua coleção. Suas partidas. Seus backups.**

Identifique o que precisa de backup, compare as cópias existentes e organize as trocas entre dispositivos. PS5 Backup Center reúne inventário, backups, sincronização e transferências na TV e no navegador.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Siga a gente** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Software livre. Sem assinatura.

## O que você pode fazer

- Explorar jogos, aplicativos e ROMs; escolher conteúdo completo, partidas, estados ou configurações compatíveis.
- Comparar backups, gerenciar versões e agendar planos com rotação opcional.
- Acompanhar tarefas no navegador enquanto o motor continua após fechar o aplicativo da TV.

## Biblioteca · Sincro

Backups armazenados e partidas ativas são diferentes. Escolha as cópias a manter entre PS5 ou com um NAS. Os IDs locais podem mudar entre consoles: a conta de destino importa. Switch ↔ Eden / ProsperoEden usa JKSV e ftpd no Switch. Aplicativos e configurações compatíveis têm regras próprias. Jogos completos usam Transferências.

## Novidades da 3.0

- Em dispositivos, adicione o NAS ou console e confira a identidade antes de salvar. No NAS, escolha o protocolo compatível, teste a conexão e selecione a pasta. Entre PS5, confirme o código de associação; no Switch prepare ftpd e uma exportação JKSV. FTP / FTPS, SMB e WebDAV são compatíveis. “Usado para” escolhe se o NAS serve para saves, sincro ou ambos.
- Para a nuvem, abra Dispositivos › Nuvem: escolha um serviço S3 (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) e digite as chaves — o QR code abre o mesmo formulário no seu celular para colá-las — ou pCloud, Koofr, Nextcloud com sua conta. Conecte o Google Drive e o OneDrive pessoal pelo celular. O acesso ao Dropbox é limitado durante o desenvolvimento.
- Teclado completo na tela.

## Novidades da 2.98

- **A biblioteca do outro PS5**: navegue daqui pelos jogos, apps e saves dele (TV e web) e faça backup a distância.
- **Arquivos**: copie, mova ou exclua qualquer arquivo entre este PS5, USB, o NAS, um Switch e o outro PS5; excluir pede várias confirmações.
- **Desinstalar um jogo**, aqui ou no outro PS5; os saves são copiados antes.
- **SMB 2/3** (Windows, Synology, QNAP), além de FTP/FTPS; **Églantine** (Switch 2); reiniciar o console pelo app.
- **Conexão pela Internet** opcional e criptografada com um PS5 longe de casa (porta 52373); na rede local, porta 52370.

## Instalação

1. Baixe `PPSA99950.zip` da [versão mais recente](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) e confira o SHA-256 (`SHA256SUMS`).
2. Descompacte e copie a pasta `PPSA99950` para `/data/homebrew/` no console (FTP ou USB).
3. Abra o **PS5 Backup Center** pelo seu inicializador de homebrew: o app inicia o motor sozinho. Opcional: o `…-engine.elf` da versão inicia só o motor por um carregador de ELF (porta 9021).

O app procura sozinho novas versões neste repositório, avisa no Início e pode instalá-las, com volta à versão anterior.

## TV / Web

- **Início**
- **Biblioteca**
- **Progresso**
- **Saves**
- **Sincro**
- **Transferências**
- **Dispositivos**
- **Tarefas**
- **Configurações**

## Configurações

Escolha entre 19 idiomas e oito temas. Sons, música de fundo e volume são controles separados. Revise fontes, itens ignorados, usuários e dispositivos antes de mudar associações. As novidades permitem reler as alterações. Os créditos incluem autores, licenças e fontes dos componentes.

## Outros projetos

PS5 Center é um projeto futuro mais amplo, com escopo e roteiro a definir em conjunto; não se limita à gestão de jogos e aplicativos e ainda não foi desenvolvido. PS5 Connector explora ampliar os recursos dos consoles com conectores e soluções existentes. NAS, compartilhamentos e USB são exemplos, não um escopo fechado. Não há protótipo ou data anunciados.

## Apoiar

O PS5 Backup Center é gratuito e continuará sendo. Se o app ajuda você, você pode apoiar o desenvolvimento (no app: o ♥ no canto superior direito). Cripto abaixo: envie só pela rede indicada. Presentes, Ko-fi, Patreon e metas: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Primeiros passos

- [Primeiros passos](../guides/01-start.pt-BR.md)
- [Backups e restauração no dia a dia](../guides/02-everyday.pt-BR.md)
- [Destinos e consoles associados](../guides/03-destinations.pt-BR.md)
- [Jogos e transferências](../guides/04-transfers.pt-BR.md)
- [Emuladores e ROMs](../guides/05-emulators.pt-BR.md)
- [Configurações e atualizações](../guides/06-settings.pt-BR.md)
- [Resolver problemas](../guides/07-troubleshooting.pt-BR.md)
- [Para desenvolvedores](../guides/08-developers.pt-BR.md)
- [Projeto e apoio](../guides/09-project.pt-BR.md)
