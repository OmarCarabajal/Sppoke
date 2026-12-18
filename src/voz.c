/*
 Sppoke programa de texto a voz
 Archivo: voz.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 funciones para traducir texto a voz
 y reproducir audios

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "voz.h"

#define VOZ_PIPER "voces/es_ES-davefx-medium.onnx"
#define WAV_TMP "/tmp/sppoke.wav"

static int hay_piper(void)
{
  if (access(VOZ_PIPER, R_OK) != 0)
    return 0;
  if (access("/usr/bin/piper-tts", X_OK) != 0)
    return 0;
  return 1;
}

static void esperar(pid_t pid)
{
  int estado;

  waitpid(pid, &estado, 0);
}

/* Lectura postapocaliptica: robot, pero lee siempre */
static void hablar_espeak(char *ruta)
{
  pid_t pid;
  int devnull;

  pid = fork();
  if (pid == 0) {
    devnull = open("/dev/null", O_WRONLY);
    dup2(devnull, STDERR_FILENO);
    execlp("espeak-ng", "espeak-ng", "-v", "es", "-s130", "-p50", "-f", ruta, NULL);
    _exit(1);
  }
  esperar(pid);
}

static void reproducir_wav(void)
{
  pid_t pid;
  int devnull;

  pid = fork();
  if (pid == 0) {
    devnull = open("/dev/null", O_WRONLY);
    dup2(devnull, STDOUT_FILENO);
    dup2(devnull, STDERR_FILENO);
    execlp("ffplay", "ffplay", "-nodisp", "-autoexit", WAV_TMP, NULL);
    _exit(1);
  }
  esperar(pid);
}

static void hablar_piper(char *ruta)
{
  pid_t pid;
  int fd_texto;
  int devnull;

  pid = fork();
  if (pid == 0) {
    fd_texto = open(ruta, O_RDONLY);

    if (fd_texto < 0)
      _exit(1);

    dup2(fd_texto, STDIN_FILENO);
    devnull = open("/dev/null", O_WRONLY);
    dup2(devnull, STDERR_FILENO);

    execlp("piper-tts", "piper-tts", "-m", VOZ_PIPER, "-f", WAV_TMP, NULL);
    _exit(1);
  }
  esperar(pid);
  reproducir_wav();
}

void hablar_archivo(char *ruta)
{
  if (hay_piper())
    hablar_piper(ruta);
  else
    hablar_espeak(ruta);
}

void hablar_texto(char *texto)
{
  FILE *f;
  char ruta[] = "/tmp/sppoke_texto.txt";

  f = fopen(ruta, "w");
  if (f == NULL)
    return;

  fputs(texto, f);
  fclose(f);

  hablar_archivo(ruta);
}

pid_t reproducir_ogg_fondo(const char *ruta, const char *volumen) {
  pid_t pid;
  char filtro[32];

  snprintf(filtro, sizeof(filtro), "volume=%s", volumen);

  pid = fork();
  if (pid == 0) {
    int devnull = open("/dev/null", O_RDWR);
    if (devnull >= 0) {
      dup2(devnull, STDIN_FILENO);
      dup2(devnull, STDOUT_FILENO);
      dup2(devnull, STDERR_FILENO);
    }
    execlp("ffplay", "ffplay", "-nodisp", "-autoexit",
           "-loglevel", "quiet", "-af", filtro, ruta, NULL);
    _exit(1);
  }
  return pid;
}