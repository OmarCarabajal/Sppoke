/*
 Sppoke programa de texto a voz
 Archivo: bienvenida.h
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 header bienvenida

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef _BIENVENIDA_H
#define _BIENVENIDA_H
#include "layout.h"

void ingresar_mostrar_nombre(Layout *L);
void dibujar_info(Layout *L);
void saludo_voz();
void ingresa_texto_voz();

#endif