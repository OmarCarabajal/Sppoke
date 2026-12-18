/*
 Sppoke programa de texto a voz
 Archivo: voz.h
 Autor:   Omar Carabajal (c) 2018
 Fecha:   2018 
 última modificacion: 18/12/26

 header voz

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef VOZ_H
#define VOZ_H
#include <sys/types.h>

void hablar_texto(char *texto);
void hablar_archivo(char *ruta);
pid_t reproducir_ogg_fondo(const char *ruta, const char *volumen);

#endif