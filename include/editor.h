/*
 Sppoke programa de texto a voz
 Archivo: editor.h
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 header editor

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef EDITOR_H
#define EDITOR_H
#define _XOPEN_SOURCE_EXTENDED
#define EDITOR_LEER  0
#define EDITOR_SALIR 1
#include <ncurses.h>
#include <wchar.h>

typedef struct {
  wchar_t **lineas;
  int n_lineas;
  int capacidad;
  int fila;
  int col;
  int scroll;
} Editor;

void editor_init(Editor *e);
void editor_free(Editor *e);
int  editor_correr(Editor *e, WINDOW *win);
int editor_cargar(Editor *e, const char *ruta);
int  editor_guardar(Editor *e, const char *ruta);

#endif