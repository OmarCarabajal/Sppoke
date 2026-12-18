/*
 Sppoke programa de texto a voz
 Archivo: layout.h
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 header layout

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef LAYOUT_H
#define LAYOUT_H
#include <ncurses.h>

typedef struct {
  int filas;
  int cols;
  int tam_min_ok;

  int info_h;
  int info_w;
  int info_y;
  int info_x;

  int marco_h;
  int marco_w;
  int marco_y;
  int marco_x;

  int texto_h;
  int texto_w;
  int texto_y;
  int texto_x;

  int menu_h;
  int menu_w;
  int menu_y;
  int menu_x;

  int logo_y;
  int logo_x;
} Layout;

extern int filas;
extern int cols;

Layout calc_layout(int filas, int cols);
void init_curses();

#endif