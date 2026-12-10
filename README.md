Instrucciones de clonación

  Abrir Git Bash en la carpeta donde quieras guardar el proyecto, ejemplo:
    cd /c/Users/usuario/Documents
  Ejecuta: git clone https://github.com/hdezglezcelina sudo/Graficacion_por_Computadora.git
  Entrar a la carpeta: cd Graficacion_por_Computadora



Dependencias

    Compilador GCC: permite compilar los archivos escritos en C.
    OpenGL: librería utilizada para los gráficos en 2D y 3D.
    FreeGLUT: permite crear ventanas, manejar eventos y dibujar mediante OpenGL.
    SOIL: permite cargar imágenes y utilizarlas como texturas.
    miniaudio: permite reproducir audio.
    Raylib: librería utilizada para el desarrollo de gráficos y elementos visuales en 2D y 3D.
    


Compilación

Despues de ya tener clonado el repositorio y todas las dependencias instaladas:
Forma 1:
    desde cmd entrar a la carpeta del proyecto:
      cd carpeta/del/proyecto
      cd bin_build
    .\compilar.bat

Forma 2: 
    Entrar a explorador de archivos 
    Ubicarse en la carpeta 
      ...\Graficacion_por_Computadora\bin_build
    Abrir el archivo (con doble Clickk) compilar.bat

Forma 2:
    Abrir cmd
    Entrar a la carpeta src main donde se tenga clonado el repositorio
      cd ...\Graficacion_por_Computadora\src\main
    Despues ejecutar:
      gcc Menu.c -o Menu.exe -lSOIL -lfreeglut -lopengl32 -lglu32 -lgdi32
    Al final:
      .\Menu.exe




Controles:


Pantalla Menú:
  Flecha arriba / abajo: Para cambiar de opciones
  Enter: Ir a la opcion seleccionada
  Esc: Cerrar el programa


Animación inicial
  P o p: Pausar o reanudar la animación y su música.
  Click en el botón de cerrar: Salir de la animación y regresa al menú.
  Click en el botón de pausar/reanudar: Pausar o continuar la reproducción.
  Click en el botón de reiniciar: Reiniciar la animación desde el inicio.


Videojuego 3D
  Cámara
    Flecha izquierda: Girar la cámara hacia la izquierda.
    Flecha derecha: Girar la cámara hacia la derecha.
    Flecha arriba: Inclinar la cámara hacia arriba.
    Flecha abajo: Inclinar la cámara hacia abajo.
    1: Acercar la cámara.
    2: Alejar la cámara.

  Seleccion de plantas y tematica:
    Click sobre una planta del panel: Seleccionarla o quitarla de la selección.
    Click en el botón de confirmación: Confirmar la selección de plantas. Se requieren cinco plantas.
    Click en la opción de día: Iniciar la partida con ambiente de día.
    Click en la opción de noche: Iniciar la partida con ambiente de noche.

  Juego 3D:
    Click sobre un sol: Recogerlo.
    Click sobre una planta seleccionada y después en una casilla libre: Colocar la planta en el jardín si hay soles suficientes.
    Click en el botón de cerrar: Salir del videojuego.
    Click en el botón de pausar/reanudar: Pausar o reanudar la partida.
    Click en el botón de reiniciar: Reiniciar la partida. Este botón aparece cuando la partida ya inició.
    Click en Vamos al ganar: Abrir la escena de diálogo con el jefe.


Rostro 3D y diálogos del jefe
  Tecla 1: Mostrar la primera expresión.
  Tecla 2: Mostrar la segunda expresión.
  Tecla 3: Mostrar la tercera expresión.
  Tecla 4: Mostrar la cuarta expresión.

  O o o: Activar la proyección ortográfica.
  P o p: Activar la proyección en perspectiva.
  F o f: Activar la proyección mediante frustum.
  +: Aumentar la escala del modelo.
  -: Disminuir la escala del modelo.
  x / y / z (minúsculas): Trasladar el rostro en sentido positivo del eje correspondiente.
  X / Y / Z (mayúsculas): Trasladar el rostro en sentido negativo del eje correspondiente.
  Flecha arriba / abajo: Rotar el rostro en el eje X.
  Flecha izquierda / derecha: Rotar el rostro en el eje Y.
  N o n: Restablecer rotaciones, traslaciones y escala.

  Diálogos
    Enter: Avanzar el diálogo o confirmar el paso actual.
    A o a: Elegir la primera opción del diálogo cuando se muestran opciones.
    B o b: Elegir la segunda opción del diálogo cuando se muestran opciones.
    Q o q: Cerrar la escena.
    Esc: Cerrar la escena.



Nota importante a considerar:
  Los comandos de rutas para pasar de una ventana a otra o acceder a recursos estan escritos en rutas de windows, por lo que no funcionará correctamente en Linux sin realizar las adaptaciones necesarias.
  Para utilizarlo en Linux, sería necesario adaptar las rutas, los comandos de compilación y ejecución, así como la configuración de las dependencias.