/*
 Sppoke programa de texto a voz
 Archivo: sppoke.h
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 header sppoke

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef _SPPOKE_H
#define _SPPOKE_H
#define RUTA_NOMBRE   "datos/nombre"
#define RUTA_TEXTO    "datos/texto.txt"
#include "layout.h"
#include <ncurses.h>

int  sppoke(Layout *L, int);
void despedida_txt(Layout *L);
void despedida_audio();
void fmenu(Layout *L);
void menu(Layout *L);
void leer_texto();
void marco(Layout *L);
WINDOW *win_escribir(Layout *L);
void fin(Layout *L);

#endif