# 🗣 Sppoke 1.0 — texto a voz, escrito en C

## 📜 Historia del proyecto

Este software forma parte de la serie de programas desarrollados originalmente entre 2017 y 2018.

Sppoke es un lector: escribís un texto y te lo lee en voz alta.
Nada más, y nada menos. El que lo quiera ampliar, que lo amplíe.

---

## 🕹 ¿Cómo se usa?

La interfaz es bastante intuitiva:

- Al entrar te pide tu nombre y te saluda.
- Escribís el texto y se lee con **Esc**.
- Con **1** empezás un texto nuevo.
- Con **Ctrl+Q** salís.

El editor banca tildes, eñes y textos largos, con scroll.

---

## 🛠 Requisitos e instalación

Necesitás un sistema Linux, las herramientas básicas de compilación:

- `ncurses`: la interfaz en terminal. Se usa la versión ancha,
  `ncursesw`, para que se vean bien las tildes.
- `ffmpeg`: trae `ffplay`, que reproduce el audio.
- `piper-tts`: la voz principal.
- `espeak-ng`: voz de respaldo, por si Piper no está.

### Debian, Ubuntu y derivados

```bash
sudo apt update
sudo apt install build-essential libncurses-dev ffmpeg espeak-ng curl

# Piper no está en los repos de Ubuntu, se baja el binario oficial
curl -L -o /tmp/piper.tar.gz \
  https://github.com/rhasspy/piper/releases/latest/download/piper_linux_x86_64.tar.gz
sudo tar -xzf /tmp/piper.tar.gz -C /opt
sudo ln -s /opt/piper/piper /usr/local/bin/piper-tts
```

El enlace se llama `piper-tts` porque así lo llama el programa,
igual que el paquete de Arch.

### Arch Linux y derivados

```bash
sudo pacman -S base-devel ncurses ffmpeg espeak-ng
yay -S piper-tts
```

### La voz

Descargar el modelo de voz en español y dejarlo en la carpeta `voces/`:

```bash
mkdir -p voces datos
curl -L -o voces/es_ES-davefx-medium.onnx \
  https://huggingface.co/rhasspy/piper-voices/resolve/main/es/es_ES/davefx/medium/es_ES-davefx-medium.onnx
curl -L -o voces/es_ES-davefx-medium.onnx.json \
  https://huggingface.co/rhasspy/piper-voices/resolve/main/es/es_ES/davefx/medium/es_ES-davefx-medium.onnx.json
```

### Compilación y ejecución

1. Cloná el repositorio.
2. Compilá enlazando la librería ncurses:

   ```bash
   gcc -Wall -Wextra src/*.c -Iinclude -o sppoke -lncursesw -lpthread
   ```

3. Ejecutá el programa desde la carpeta del proyecto:

   ```bash
   ./sppoke
   ```

Importante: ejecutarlo desde la carpeta del proyecto, porque las rutas
(`datos/`, `voces/`, `assets/`) son relativas.

La terminal tiene que soportar UTF-8 para que se vean bien las tildes.

---

## 📸 Capturas

[sppoke](imagenes/scrshot.png)

---

## 📄 Licencia

Ver el archivo `LICENSE`.

---

*Omar Carabajal · 18 Dic 2026 · Daireaux, Buenos Aires, Argentina*
