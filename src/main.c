/*
 Sppoke programa de texto a voz
 Archivo: main.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 progrmam principal

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include "bienvenida.h"
#include "layout.h"
#include "sppoke.h"
#include "editor.h"
#include <locale.h>

int main(void) {
  Layout L;

  init_curses();
  setlocale(LC_ALL, "");
  L = calc_layout(filas, cols);

  if (!L.tam_min_ok) {
    mvprintw(filas / 2, 2, "Agrandá la terminal, minimo 80x24");
    refresh();
    getch();
    endwin();
    return 0;
  }

  ingresar_mostrar_nombre(&L);

  marco(&L);
  fmenu(&L);
  dibujar_info(&L);
  saludo_voz();
  ingresa_texto_voz();

  if (sppoke(&L, 1) == EDITOR_SALIR)
  	fin(&L);
  else
  	menu(&L);

  return 0;
}
