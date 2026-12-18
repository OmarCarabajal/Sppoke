/*
 Sppoke programa de texto a voz
 Archivo: sppoke.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 funciones para escribir leer texto
 dibuja el marco y el menú

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/

/* COLOR_BLACK   0
 * COLOR_RED     1
 * COLOR_GREEN   2
 * COLOR_YELLOW  3
 * COLOR_BLUE    4
 * COLOR_MAGENTA 5
 * COLOR_CYAN    6
 * COLOR_WHITE   7
 * */

#include "voz.h"
#include "layout.h"
#include "editor.h"
#include "sppoke.h"
#include "bienvenida.h"
#include <ncurses.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>
#include <sys/wait.h>

int sppoke(Layout *L, int cargar) {
  WINDOW *vesc;
  Editor editor;
  int como_salio;

  vesc = win_escribir(L);
  editor_init(&editor);
  if (cargar)
    editor_cargar(&editor, RUTA_TEXTO);
  como_salio = editor_correr(&editor, vesc);
  curs_set(0);

  editor_guardar(&editor, RUTA_TEXTO);
  editor_free(&editor);

  if (como_salio == EDITOR_SALIR)
    return EDITOR_SALIR;

  leer_texto();
  return EDITOR_LEER;
}

void despedida_txt(Layout *L) {
	FILE *name;
	int c, i, len;
	char dir[30];
	char *pnombre, nombre[30];
	int epig = LINES-1;
	i = 0;

	strcpy(dir, RUTA_NOMBRE);
	curs_set(0);
	attron(A_BOLD);
	mvprintw(epig, L->marco_x,"Regresa Pronto ");

	name = fopen(dir, "r");
	if(name == NULL){
		printw("El directorio no existe");
		exit(-1);
	}

	while((nombre[i++] = (c = fgetc(name))) != EOF)
		;
	nombre[i] = '\0';

	fclose(name);
	len = strlen(nombre);
	pnombre = malloc((len + 1) * sizeof(char));
	strcpy(pnombre, nombre);
	attron(COLOR_PAIR(2));
	printw("%s", nombre);
	attroff(A_BOLD|COLOR_PAIR(2));
	addch('!');
	refresh();
}

void despedida_audio() {
	hablar_texto("Regresa pronto");
	hablar_archivo(RUTA_NOMBRE);
}



void fmenu(Layout *L) {
	const char *char_menu = "[Spokke Menu]                      "
                          "[1] Leer otro texto"
                          "                  [Ctrl+Q] Salir";
  WINDOW *win;

  win = newwin(L->menu_h, L->menu_w, L->menu_y, L->menu_x);
  wattron(win, COLOR_PAIR(1));
  box(win, 0, 0);
  wattroff(win, COLOR_PAIR(1));
  mvwprintw(win, 1, 3, "%s", char_menu);
  wrefresh(win);
}

void menu(Layout *L) {
  int c, salir;

  salir = 0;
  curs_set(0);

  while (!salir) {
    fmenu(L);
    dibujar_info(L);

    c = getch();

    switch (c) {
      case 27:              /* Esc relee siempre */
        leer_texto();
        break;

      case '1':             /* Leer otro texto */
  			marco(L);
  			dibujar_info(L);
  			hablar_texto("Ingresa el texto. Luego presiona escape para leer.");
  			if (sppoke(L, 0) == EDITOR_SALIR) {
  			  salir = 1;
  			  fin(L);
  			}
  			break;

      case 17:             /* Ctrl+Q Salir */
        salir = 1;
        fin(L);
        break;

      default:
        beep();
        break;
    }
  }
}

void despedida_visual(void)
{
  int i, n;
  int tecla, salir;
  pid_t pid_despedida;
  char tema[] = "Free Software Song - Richard Stallman - "
                "USA SOFTWARE LIBRE !! - ";
  n = 2;
  salir = 0;

  curs_set(0);
  move(LINES - 1, 0);
  clrtoeol();

	napms(3000);

  pid_despedida = reproducir_ogg_fondo("assets/sonido/despedida.ogg", "0.75");
  nodelay(stdscr, TRUE);

  while (!salir) {
    for (i = 0; i < (int)strlen(tema) && !salir; i++) {
      mvdelch(LINES - 1, COLS - n);
      attron(COLOR_PAIR(4));
      mvprintw(LINES - 1, COLS - 2, "%c", tema[i]);
      attroff(COLOR_PAIR(4));
      refresh();
      napms(200);
      if (n == COLS)
        n = COLS - 1;
      n++;

      tecla = getch();
      if (tecla == 17)
        salir = 1;
      if (waitpid(pid_despedida, NULL, WNOHANG) > 0)
        salir = 1;
    }
  }

  nodelay(stdscr, FALSE);
  napms(4000);
  kill(pid_despedida, SIGTERM);
  waitpid(pid_despedida, NULL, 0);
}

void leer_texto() {
	hablar_archivo(RUTA_TEXTO);
}

void marco(Layout *L)
{
  WINDOW *win;

  curs_set(0);
  win = newwin(L->marco_h, L->marco_w, L->marco_y, L->marco_x);
  wattron(win, A_BOLD | COLOR_PAIR(1));
  box(win, 0, 0);
  wattroff(win, A_BOLD | COLOR_PAIR(1));
  wrefresh(win);
}

void fin(Layout *L) {
	despedida_txt(L);
  hablar_texto("Regresa pronto");
  hablar_archivo(RUTA_NOMBRE);
  despedida_visual();
  endwin();
}

WINDOW *win_escribir(Layout *L)
{
  WINDOW *win;

  curs_set(1);
  win = newwin(L->texto_h, L->texto_w, L->texto_y, L->texto_x);
  wmove(win, 0, 0);
  wattron(win, COLOR_PAIR(4));
  keypad(win, TRUE);
  scrollok(win, TRUE);
  wrefresh(win);
  return win;
}
