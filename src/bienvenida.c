/*
 Sppoke programa de texto a voz
 Archivo: bienvenida.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 funciones all innicio del programa

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include "layout.h"
#include "voz.h"
#include "sppoke.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <ncurses.h>

void ingresar_mostrar_nombre(Layout *L) {
  WINDOW *win;
  int fd;
  int win_h, win_w;
  int win_y, win_x;
  char name[30];
  const char *titulo;

  win_h = 7;
  win_w = 44;
  win_y = (L->filas - win_h) / 2;
  win_x = (L->cols - win_w) / 2;
  titulo = "BIENVENIDO A SPPOKE";

  win = newwin(win_h, win_w, win_y, win_x);
  box(win, 0, 0);

  mvwprintw(win, 2, (win_w - (int)strlen(titulo)) / 2, "%s", titulo);
  mvwprintw(win, 4, 3, "Escribe tu nombre: ");
  wrefresh(win);

  hablar_texto("Bienvenido a Sppoke. Escribe tu nombre, luego presiona enter.");

  echo();
  curs_set(1);
  mvwgetnstr(win, 4, 22, name, 20);
  noecho();
  curs_set(0);

  fd = open(RUTA_NOMBRE, O_CREAT | O_WRONLY | O_TRUNC, 0600);
  if (fd >= 0) {
    write(fd, name, strlen(name));
    close(fd);
  }

  delwin(win);
  clear();
  refresh();
}

void dibujar_info(Layout *L) {
  FILE *f;
  char nombre[30];
  char derecha[] = "[Esc] Leer";
  int i;

  nombre[0] = '\0';
  f = fopen(RUTA_NOMBRE, "r");
  if (f != NULL) {
    if (fgets(nombre, sizeof(nombre), f) != NULL) {
      for (i = 0; nombre[i] != '\0'; i++) {
        if (nombre[i] == '\n')
          nombre[i] = '\0';
      }
    }
    fclose(f);
  }

  move(L->marco_y - 1, L->info_x);
  clrtoeol();
  
  attron(COLOR_PAIR(4));
  mvprintw(L->marco_y - 1, L->info_x, "Texto de: ");
  attroff(COLOR_PAIR(4));
  
  attron(COLOR_PAIR(2));
  printw("%s", nombre);
  attroff(COLOR_PAIR(2));
  
  attron(COLOR_PAIR(4));
  mvprintw(L->marco_y - 1,
           L->info_x + L->info_w - (int)strlen(derecha) - 1,
           "%s", derecha);
  attroff(COLOR_PAIR(4));
  refresh();

}

/* saluda al usuario */
void saludo_voz() {
	hablar_texto("Hola");
	hablar_archivo(RUTA_NOMBRE);
}

void ingresa_texto_voz() {
	hablar_texto("Ingresa el texto y presiona escape para leer");
}
