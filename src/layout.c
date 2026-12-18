/*
 Sppoke programa de texto a voz
 Archivo: layout.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 calcula el espacio de la pantalla para dibujar
 inicia ncurses

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include "layout.h"

int filas;
int cols;

Layout calc_layout(int filas, int cols) {
  int bloque_h;
  int start_y;
  Layout L = {0};

  L.filas = filas;
  L.cols = cols;

  if (filas < 24 || cols < 80) {
    L.tam_min_ok = 0;
    return L;
  }

  L.tam_min_ok = 1;

  /* Ancho: maximo 92, centrado. En chica, lo que entre */
  L.marco_w = cols - 4;
  if (L.marco_w > 92)
    L.marco_w = 92;

  L.info_h = 3;
  L.info_w = L.marco_w;

  L.menu_h = 3;
  L.menu_w = L.marco_w;

  /* Alto del marco: todo lo que sobra menos info, menu,
     dos separaciones y 3 del logo */
  L.marco_h = filas - L.info_h - L.menu_h - 3 - 4;
  if (L.marco_h < 8)
    L.marco_h = 8;

  bloque_h = L.info_h + 1 + L.marco_h + 1 + L.menu_h + 3;
  start_y = (filas - bloque_h) / 2;
  if (start_y < 0)
    start_y = 0;

  L.info_y = start_y;
  L.info_x = (cols - L.info_w) / 2;

  L.marco_y = L.info_y + L.info_h + 1;
  L.marco_x = (cols - L.marco_w) / 2;

  /* Texto adentro del marco, inset de 1 */
  L.texto_h = L.marco_h - 2;
  L.texto_w = L.marco_w - 2;
  L.texto_y = L.marco_y + 1;
  L.texto_x = L.marco_x + 1;

  L.menu_y = L.marco_y + L.marco_h + 1;
  L.menu_x = (cols - L.menu_w) / 2;

  L.logo_y = L.menu_y + L.menu_h;
  L.logo_x = (cols - 54) / 2;
  if (L.logo_x < 0)
    L.logo_x = 0;

  return L;
}

void init_curses() {
  initscr();
  getmaxyx(stdscr, filas, cols);
  start_color();
  use_default_colors();
  raw();
  noecho();
  keypad(stdscr, TRUE);

  // foreground, backgroud
  init_pair(1, 4, -1);    //marco ventana sppoke
  init_pair(2, 6, -1);    //nombre usuario
  init_pair(3, 3, -1);    //texto sppoke
  init_pair(4, 7, -1);    //texto sppoke

  refresh();
}