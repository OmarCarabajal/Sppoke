/*
 Sppoke programa de texto a voz
 Archivo: editor.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 el editor de texto de Sppoke

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#define _XOPEN_SOURCE_EXTENDED
#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <string.h>
#include <wctype.h>
#include "editor.h"

static wchar_t *linea_nueva(const wchar_t *texto)
{
  wchar_t *linea;
  int largo;

  largo = (int)wcslen(texto);
  linea = malloc((largo + 1) * sizeof(wchar_t));
  wcscpy(linea, texto);

  return linea;
}

static void asegurar_capacidad(Editor *e)
{
  if (e->n_lineas < e->capacidad)
    return;

  e->capacidad = e->capacidad ? e->capacidad * 2 : 16;
  e->lineas = realloc(e->lineas, e->capacidad * sizeof(wchar_t *));
}

static void insertar_linea(Editor *e, int pos, const wchar_t *texto)
{
  int i;

  asegurar_capacidad(e);
  for (i = e->n_lineas; i > pos; i--)
    e->lineas[i] = e->lineas[i - 1];

  e->lineas[pos] = linea_nueva(texto);
  e->n_lineas++;
}

static void borrar_linea(Editor *e, int pos)
{
  int i;

  free(e->lineas[pos]);
  for (i = pos; i < e->n_lineas - 1; i++)
    e->lineas[i] = e->lineas[i + 1];

  e->n_lineas--;
}

void editor_init(Editor *e)
{
  e->lineas = NULL;
  e->n_lineas = 0;
  e->capacidad = 0;
  e->fila = 0;
  e->col = 0;
  e->scroll = 0;
  insertar_linea(e, 0, L"");
}

void editor_free(Editor *e)
{
  int i;

  for (i = 0; i < e->n_lineas; i++)
    free(e->lineas[i]);

  free(e->lineas);
}

static void insertar_caracter(Editor *e, wchar_t c)
{
  wchar_t *linea;
  int largo;

  linea = e->lineas[e->fila];
  largo = (int)wcslen(linea);
  linea = realloc(linea, (largo + 2) * sizeof(wchar_t));
  memmove(linea + e->col + 1, linea + e->col,
          (largo - e->col + 1) * sizeof(wchar_t));
  linea[e->col] = c;
  e->lineas[e->fila] = linea;
  e->col++;
}

static void partir_linea(Editor *e)
{
  wchar_t *linea;

  linea = e->lineas[e->fila];
  insertar_linea(e, e->fila + 1, linea + e->col);
  linea[e->col] = L'\0';
  e->fila++;
  e->col = 0;
}

static void borrar_atras(Editor *e)
{
  wchar_t *linea;
  wchar_t *anterior;
  int largo;
  int largo_ant;

  if (e->col > 0) {
    linea = e->lineas[e->fila];
    largo = (int)wcslen(linea);
    memmove(linea + e->col - 1, linea + e->col,
            (largo - e->col + 1) * sizeof(wchar_t));
    e->col--;
  } else if (e->fila > 0) {
    anterior = e->lineas[e->fila - 1];
    linea = e->lineas[e->fila];
    largo_ant = (int)wcslen(anterior);
    largo = (int)wcslen(linea);
    anterior = realloc(anterior,
                       (largo_ant + largo + 1) * sizeof(wchar_t));
    wcscat(anterior, linea);
    e->lineas[e->fila - 1] = anterior;
    borrar_linea(e, e->fila);
    e->fila--;
    e->col = largo_ant;
  }
}

static void dibujar(Editor *e, WINDOW *win)
{
  int alto;
  int ancho;
  int i;
  int fila_pantalla;

  getmaxyx(win, alto, ancho);

  if (e->fila < e->scroll)
    e->scroll = e->fila;
  if (e->fila >= e->scroll + alto)
    e->scroll = e->fila - alto + 1;

  werase(win);
  for (i = 0; i < alto && e->scroll + i < e->n_lineas; i++) {
    fila_pantalla = i;
    mvwaddnwstr(win, fila_pantalla, 0,
                e->lineas[e->scroll + i], ancho);
  }
  wmove(win, e->fila - e->scroll, e->col);
  wrefresh(win);
}

int editor_correr(Editor *e, WINDOW *win)
{
  int codigo;
  wint_t tecla;
  int largo;

  keypad(win, TRUE);
  curs_set(1);

  while (1) {
    dibujar(e, win);
    codigo = wget_wch(win, &tecla);

    if (codigo == KEY_CODE_YES) {
      switch (tecla) {
        case KEY_BACKSPACE:
          borrar_atras(e);
          break;
        case KEY_DC:
          if (e->col < (int)wcslen(e->lineas[e->fila])) {
            e->col++;
            borrar_atras(e);
          }
          break;
        case KEY_LEFT:
          if (e->col > 0)
            e->col--;
          else if (e->fila > 0) {
            e->fila--;
            e->col = (int)wcslen(e->lineas[e->fila]);
          }
          break;
        case KEY_RIGHT:
          largo = (int)wcslen(e->lineas[e->fila]);
          if (e->col < largo)
            e->col++;
          else if (e->fila < e->n_lineas - 1) {
            e->fila++;
            e->col = 0;
          }
          break;
        case KEY_UP:
          if (e->fila > 0) {
            e->fila--;
            largo = (int)wcslen(e->lineas[e->fila]);
            if (e->col > largo)
              e->col = largo;
          }
          break;
        case KEY_DOWN:
          if (e->fila < e->n_lineas - 1) {
            e->fila++;
            largo = (int)wcslen(e->lineas[e->fila]);
            if (e->col > largo)
              e->col = largo;
          }
          break;
        case KEY_HOME:
          e->col = 0;
          break;
        case KEY_END:
          e->col = (int)wcslen(e->lineas[e->fila]);
          break;
        default:
          break;
      }
    }
    else {
      if (tecla == 27)            /* Esc: salir a leer */
        return EDITOR_LEER;
      else if (tecla == 17)       /* Ctrl+Q: sale, guarda si hay texto*/
        return EDITOR_SALIR;
      else if (tecla == L'\n' || tecla == L'\r')
        partir_linea(e);
      else if (tecla == 127 || tecla == 8)
        borrar_atras(e);
      else if (iswprint(tecla))
        insertar_caracter(e, tecla);
    }
  }
  curs_set(0);
}

int editor_cargar(Editor *e, const char *ruta) {
  FILE *f;
  char *linea;
  size_t cap;
  ssize_t leidos;
  int i;

  f = fopen(ruta, "r");
  if (f == NULL)
    return -1;

  for (i = 0; i < e->n_lineas; i++)
    free(e->lineas[i]);
  e->n_lineas = 0;

  linea = NULL;
  cap = 0;
  while ((leidos = getline(&linea, &cap, f)) != -1) {
    wchar_t *ancha;
    size_t n;

    while (leidos > 0 && (linea[leidos - 1] == '\n' || linea[leidos - 1] == '\r'))
      linea[--leidos] = '\0';

    n = mbstowcs(NULL, linea, 0);
    if (n == (size_t)-1)
      continue;

    ancha = malloc((n + 1) * sizeof(wchar_t));
    mbstowcs(ancha, linea, n + 1);

    e->lineas = realloc(e->lineas, (e->n_lineas + 1) * sizeof(wchar_t *));
    e->lineas[e->n_lineas++] = ancha;
  }
  free(linea);
  fclose(f);

  if (e->n_lineas == 0) {
    e->lineas = realloc(e->lineas, sizeof(wchar_t *));
    e->lineas[0] = wcsdup(L"");
    e->n_lineas = 1;
  }

  e->fila = e->n_lineas - 1;
  e->col = (int)wcslen(e->lineas[e->fila]);
  return 0;
}

int editor_guardar(Editor *e, const char *ruta)
{
  FILE *f;
  char *utf8;
  int i;
  int bytes;

  f = fopen(ruta, "w");
  if (f == NULL)
    return -1;

  for (i = 0; i < e->n_lineas; i++) {
    bytes = (int)wcstombs(NULL, e->lineas[i], 0);
    if (bytes < 0)
      continue;
    utf8 = malloc(bytes + 1);
    wcstombs(utf8, e->lineas[i], bytes + 1);
    fputs(utf8, f);
    fputc('\n', f);
    free(utf8);
  }

  fclose(f);
  return 0;
}