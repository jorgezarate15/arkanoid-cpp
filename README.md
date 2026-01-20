# 🎮 Arkanoid - Proyecto de Estructura de Datos

Un clon del clásico juego Arkanoid desarrollado en C++ utilizando la biblioteca Raylib. Este proyecto fue creado como práctica de estructuras de datos, implementando conceptos de programación orientada a objetos.

## 📸 Capturas de Pantalla

![Gameplay](assets/gameplay.png)

## 🎥 Video Demostrativo

[![Ver video en YouTube](https://img.shields.io/badge/YouTube-Video_Demo-red?style=for-the-badge&logo=youtube)](https://youtube.com/shorts/gYqvTvBxh3o?feature=share)

🎬 **[Haz clic aquí para ver el gameplay completo](https://youtube.com/shorts/gYqvTvBxh3o?feature=share)**

## ✨ Características

- 🧱 **Múltiples tipos de bloques:**
  - **Bloques Rojos**: Destructibles con 40% de probabilidad de generar bolas adicionales
  - **Bloques Amarillos**: Destructibles normales
  - **Bloques Grises**: Indestructibles

- ⚽ **Sistema de bolas múltiples**: Las bolas se pueden duplicar al destruir bloques rojos
- 🎯 **Sistema de apuntado**: Usa las flechas para apuntar antes de disparar
- ❤️ **Sistema de vidas**: 3 vidas para completar el nivel
- 🎨 **Gráficos retro**: Estética clásica del Arkanoid original
- 🔄 **Física realista**: Rebotes y colisiones precisas

## 🎮 Controles

- **Flechas Izquierda/Derecha**: Mover la paleta y apuntar
- **Espacio**: Disparar la bola
- **R**: Reiniciar juego (cuando pierdes)
- **ESC**: Salir del juego

## 🛠️ Requisitos del Sistema

### Windows
- Sistema Operativo: Windows 7 o superior
- Compilador: MinGW-w64 (g++)
- OpenGL: 1.1 o superior

### Bibliotecas Incluidas
- Raylib 4.5.0 (compilada con soporte OpenGL 1.1 para compatibilidad con hardware antiguo)

## 📦 Instalación y Compilación

### Prerrequisitos
1. Instalar MinGW-w64:
   - Descargar desde: https://www.mingw-w64.org/
   - Asegurarse de que `g++` esté en el PATH del sistema

### Compilar el Proyecto

**Opción 1: Usando VS Code**
1. Abrir el proyecto en VS Code
2. Presionar `Ctrl+Shift+B` o ir a Terminal > Run Build Task
3. Seleccionar "Compilar Raylib"

**Opción 2: Línea de comandos**
```bash
g++ src/main.cpp -o arkanoid.exe -I./raylib-gl11/include -L./raylib-gl11/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```

### Ejecutar el Juego
```bash
.\arkanoid.exe
```

## 📂 Estructura del Proyecto

```
arkanoit/
├── .vscode/
│   ├── c_cpp_properties.json    # Configuración de IntelliSense
│   └── tasks.json               # Tarea de compilación
├── raylib-gl11/                 # Raylib compilado con OpenGL 1.1
│   ├── include/                 # Headers de Raylib
│   │   ├── raylib.h
│   │   ├── raymath.h
│   │   └── rlgl.h
│   └── lib/                     # Biblioteca estática
│       └── libraylib.a
├── src/
│   └── main.cpp                 # Código fuente principal
├── arkanoid.exe                 # Ejecutable del juego
└── README.md                    # Este archivo
```

## 🏗️ Arquitectura del Código

El proyecto está estructurado usando Programación Orientada a Objetos:

### Clases Principales

#### `Bola`
- Maneja la posición, velocidad y física de las bolas
- Métodos: `Actualizar()`, `Dibujar()`, `Lanzar()`, `Duplicar()`

#### `Paleta`
- Controla el movimiento de la paleta del jugador
- Gestiona el apuntado y lanzamiento de la bola
- Métodos: `Actualizar()`, `Dibujar()`, `ComprobarColisionBola()`

#### `Bloque`
- Representa cada bloque del juego
- Maneja los diferentes tipos y colisiones
- Métodos: `Dibujar()`, `ComprobarColision()`

#### `Juego`
- Clase principal que coordina todos los elementos
- Gestiona el estado del juego, vidas y niveles
- Métodos: `IniciarJuego()`, `Actualizar()`, `Dibujar()`

### Estructuras de Datos Utilizadas

- **`std::vector`**: Para almacenar las colecciones de bolas y bloques de forma dinámica
- **Enumeraciones**: Para estados del juego y tipos de bloques
- **Estructuras**: `Vector2` de Raylib para posiciones y velocidades

## 🔧 Características Técnicas

- **Lenguaje**: C++17
- **Biblioteca Gráfica**: Raylib 4.5.0
- **API Gráfica**: OpenGL 1.1 (para compatibilidad con hardware antiguo)
- **FPS**: 60 frames por segundo
- **Resolución**: 300x600 píxeles (estilo arcade retro)

## 🐛 Solución de Problemas Conocidos

### Error: "WGL: OpenGL profile requested but unavailable"
**Solución**: Este proyecto incluye Raylib compilado con OpenGL 1.1 para evitar este problema en sistemas con drivers antiguos.

### El juego no compila
- Verificar que MinGW esté instalado correctamente
- Asegurarse de que las rutas en `tasks.json` sean correctas
- Verificar que la carpeta `raylib-gl11` exista con todos los archivos

## 🎓 Conceptos de Estructura de Datos Aplicados

1. **Vectores Dinámicos**: Gestión dinámica de bolas y bloques
2. **Encapsulamiento**: Cada clase maneja sus propios datos
3. **Herencia y Polimorfismo**: Estructura orientada a objetos
4. **Algoritmos de Colisión**: Detección de colisiones círculo-rectángulo
5. **Gestión de Estado**: Máquina de estados para el flujo del juego

## 🤝 Contribuciones

Las contribuciones son bienvenidas. Si deseas mejorar el proyecto:

1. Fork el repositorio
2. Crea una rama para tu feature (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add some AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## 📝 Licencia

Este proyecto es de código abierto y está disponible para fines educativos.

## 🙏 Créditos

- **Raylib**: [https://www.raylib.com/](https://www.raylib.com/) - Biblioteca gráfica utilizada
- **Arkanoid Original**: Taito Corporation (1986) - Inspiración del juego
- **Desarrollador**: [Jorge zarate]


---

⭐ Si te gustó este proyecto, no olvides darle una estrella en GitHub!
