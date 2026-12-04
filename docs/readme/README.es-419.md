<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Respaldos: una tarjeta Respaldo completo (último archivo, Respaldar, Restaurar, plan, archivos por consola); la Papelera pasa a ≡ Acciones.
- Respaldo completo: marcar los juegos toma todos (interno, discos externos, instalados por la consola, paquetes .pkg), con el total real.
- Transferencias › Copia completa › Restaurar: elige una copia completa (discos, NAS), mira su informe —«si tu SSD está intacto» y «si tu SSD se perdió»— y luego un plan que compara cada categoría con la consola sin tocar nada.
- Restauración en un orden seguro (ajustes, partidas, apps, juegos, capturas): un archivo más reciente en la consola se conserva, lo que se reemplaza se aparta antes, nunca durante una partida. Cuentas y sistema: guiados más adelante.
- Copia completa › Restaurar: las partidas se restauran una a una con la importación verificada (juego cerrado, copia de seguridad, control final), en el perfil elegido; desde otra PS5, cada perfil de la copia se asocia a un perfil de aquí (Options en la TV, menús en la web), con nueva firma.
- Restaurar: «Verificar el archivo» relee cada archivo de una copia completa (huellas del manifiesto) e indica los que faltan o están dañados, antes de restaurar nada.
- Copia completa: los ajustes de Backup Center (planes, emuladores, preferencias de sincronización, dispositivos sin sus contraseñas) están en el archivo; al restaurar, vuelven los planes que faltan y se indican los dispositivos que reconectar.
- Respaldo completo › informe › Hazlo tú: la lista de reanudación, en orden (nombre de la consola, arranque, identificadores, apps, partidas, conexiones, Juego remoto, dispositivos, respaldo de Sony), cada paso verificado en la consola.
- Planes: «Después de cada partida» respalda la partida del juego que acabas de cerrar, 1 min después, al destino del plan.
- Respaldo de Sony: copiado al almacenamiento interno, otra memoria, un NAS, una nube o la otra PS5, y devuelto a una memoria USB para restaurar.
- Empezar › Respaldo de Sony en memoria USB: guía hasta la pantalla de Sony, nuevo respaldo reconocido al volver, confirmación y luego copia verificada al NAS o a una nube.
- Respaldo completo › informe › Trofeos: restauración guiada, perfil de origen y de destino a elegir, copia previa y deshacer; desde otra PS5 solo con la misma cuenta.
- Transferencias: modo simple por defecto (Copiar o Mover); ≡ Acciones › Modo experto para Comprimir, Sincronizar, el respaldo completo y los archivos.
- Transferencias en curso se convierte en un administrador: En curso, En espera, Terminadas, Fallidas; pausa, reanudar, «Pasar al primer lugar», pausar todo.
- Transferencias › Paquetes .pkg: los juegos instalados por la consola aparecen, se copian, se mueven (una confirmación) y se desinstalan; también desde la ficha del juego (Triángulo › Enviar a… / Desinstalar).
- Transferencias: de un NAS a otro, por Archivos (copia verificada).
- Papelera: «Restaurar todo» devuelve de una vez todo lo que se envió allí el mismo día.
- Hacia un NAS, los archivos pequeños van por tres conexiones en paralelo: un respaldo completo va más rápido.
- PS5 a distancia: la PS5 abre sola su puerto en el router (UPnP, NAT-PMP) y dice qué bloquea.
- Nuevos dispositivos: NAS por SFTP (contraseña o clave; la clave del NAS se comprueba en cada conexión) y por NFS (la carpeta compartida se encuentra sola), en la TV y la web.
- Envía una partida o un juego a un amigo, siempre después de «Aceptar» en su TV: su partida se guarda primero, y el acceso dado solo sirve para ese envío.
- Partidas de PS4: se restauran en la consola como las de PS5 (imagen y clave de la partida), desde una copia o desde una copia completa, con la misma copia de seguridad y la misma verificación.
- En la primera instalación, cuatro pantallas: Bienvenida, Lo esencial, La app hermana, Teléfono. Nunca después de una actualización.
- Configuración: 11 apartados con los nombres y el orden de PS5 Center; cada ajuste conserva su lugar, □ (o las pastillas en la web) pasa de una parte a otra de un apartado.
- Notificaciones: cada una se marca como vista o se borra; las más recientes arriba; «Marcar todo como visto».
- PS5 Center, la app hermana para gestionar todas tus consolas: comparte el motor de Backup Center, tiene su propia página web (puerto 52372) y se instala desde Backup Center.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Pantalla de inicio" width="88%">
</p>

[Primeros pasos](../guides/01-start.es-419.md) · [Medios](../media.md)

# PS5 Backup Center

**Descarga, instala y transfiere tus juegos.** Recibe juegos de otra PS5 vinculada en tu red local. Respalda, compara, sincroniza y restaura partidas entre tus PS5, unidades USB, NAS y la nube, desde la TV o el navegador. Administra aplicaciones y DLC de PS5 y partidas de Switch y emuladores compatibles.

[Novedades 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**Tu colección. Tus partidas. Tus copias de seguridad.**

Identifica qué necesita un respaldo, compara las copias existentes y organiza los intercambios entre dispositivos. PS5 Backup Center reúne inventario, respaldos, sincronización y transferencias en la TV y el navegador.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Síguenos** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Software libre. Sin suscripción.

## Qué puedes hacer

- Explorar juegos, aplicaciones y ROMs; elegir el contenido completo, partidas, estados o ajustes compatibles.
- Comparar copias guardadas, gestionar versiones y programar planes con rotación opcional.
- Seguir tareas en el navegador mientras el motor continúa tras cerrar la aplicación del televisor.

## Biblioteca · Sincro

Las copias almacenadas y las partidas activas son distintas. Elige qué copias mantener entre PS5 o con un NAS. Los identificadores locales pueden cambiar entre consolas: importa la cuenta de destino. Switch ↔ Eden / ProsperoEden usa JKSV y ftpd en Switch. Aplicaciones y ajustes compatibles tienen reglas propias. Los juegos completos pasan por Transferencias.

## Novedades de 3.0

- En dispositivos, añade el NAS o la consola y comprueba la identidad antes de guardar. Para un NAS, elige el protocolo compatible, prueba la conexión y selecciona la carpeta. Para dos PS5, confirma el código de asociación; para Switch prepara ftpd y un exportado JKSV. FTP / FTPS, SMB y WebDAV son compatibles. «Usado para» elige si el NAS guarda partidas guardadas, sincro o ambas cosas.
- Para la nube, abre Dispositivos › Nube: elige un servicio S3 (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) e ingresa sus claves —el código QR abre el mismo formulario en tu celular para que las pegues— o pCloud, Koofr, Nextcloud con tu cuenta. Conecta Google Drive y una cuenta personal de OneDrive desde tu celular. El acceso a Dropbox es limitado durante el desarrollo.
- Teclado completo en pantalla.

## Novedades en 2.98

- **La biblioteca de la otra PS5**: explora desde aquí sus juegos, apps y partidas (TV y web) y respáldalos a distancia.
- **Archivos**: copia, mueve o elimina cualquier archivo entre esta PS5, USB, el NAS, una Switch y la otra PS5; eliminar pide varias confirmaciones.
- **Desinstalar un juego**, aquí o en la otra PS5; las partidas se respaldan antes.
- **SMB 2/3** (Windows, Synology, QNAP), además de FTP/FTPS; **Églantine** (Switch 2); reiniciar la consola desde la app.
- **Enlace por Internet** opcional y cifrado con una PS5 lejos de casa (puerto 52373); en la red local, puerto 52370.

## Instalación

1. Descarga `PPSA99950.zip` de la [última versión](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) y verifica su SHA-256 (`SHA256SUMS`).
2. Descomprímelo y copia la carpeta `PPSA99950` en `/data/homebrew/` de la consola (FTP o USB).
3. Abre **PS5 Backup Center** desde tu lanzador de homebrew: la app inicia su motor sola. Opcional: el `…-engine.elf` de la versión inicia solo el motor desde un cargador de ELF (puerto 9021).

La app busca sola las nuevas versiones en este repositorio, las anuncia en Inicio y puede instalarlas, con regreso a la versión anterior.

## TV / Web

- **Inicio**
- **Biblioteca**
- **Progreso**
- **Partidas guardadas**
- **Sincro**
- **Transferencias**
- **Dispositivos**
- **Tareas**
- **Ajustes**

## Ajustes

Elige entre 19 idiomas y ocho temas. Sonidos, música de fondo y volumen son controles separados. Revisa fuentes, elementos ignorados, usuarios y dispositivos antes de cambiar una asociación. La página de novedades permite releer los cambios. En créditos se incluyen autores, licencias y fuentes de los componentes.

## Los otros proyectos

PS5 Center es un proyecto futuro más amplio, cuyo alcance y hoja de ruta se definirán juntos; no se limita a gestionar juegos y aplicaciones y aún no está desarrollado. PS5 Connector explora ampliar las capacidades de las consolas mediante conectores y soluciones existentes. NAS, recursos compartidos y USB son ejemplos, no un alcance fijo. No se anuncia prototipo ni fecha.

## Apoyar

PS5 Backup Center es gratuito y lo seguirá siendo. Si la app te ayuda, puedes apoyar su desarrollo (en la app: el ♥ arriba a la derecha). Cripto abajo: envía solo por la red indicada. Regalos, Ko-fi, Patreon y metas: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Primeros pasos

- [Primeros pasos](../guides/01-start.es-419.md)
- [Copias y restauración diaria](../guides/02-everyday.es-419.md)
- [Destinos y consolas vinculadas](../guides/03-destinations.es-419.md)
- [Juegos y transferencias](../guides/04-transfers.es-419.md)
- [Emuladores y ROMs](../guides/05-emulators.es-419.md)
- [Ajustes y actualizaciones](../guides/06-settings.es-419.md)
- [Resolver problemas](../guides/07-troubleshooting.es-419.md)
- [Para desarrolladores](../guides/08-developers.es-419.md)
- [Proyecto y apoyo](../guides/09-project.es-419.md)
