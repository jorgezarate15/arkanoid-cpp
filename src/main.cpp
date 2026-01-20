#include "raylib.h"
#include <vector>
#include <iostream>
#include <cmath>  // Agregamos esta biblioteca para sqrt()
using namespace std;

// Constantes del juego
const int anchoVentana = 300;
const int altoVentana = 600;
const int columnas = 15;
const int filas = 14;
const int anchoBloque = 20;
const int altoBloque = 20;
const float velocidadInicialBola = 3.5f;

// Enumeraciones para los tipos de bloques y estados del juego
enum TipoBloque { VACIO = 0, BLOQUE_ROJO, BLOQUE_AMARILLO, BLOQUE_GRIS };
enum EstadoJuego { INICIAL, JUGANDO, JUEGO_TERMINADO };

// Clase Bola
class Bola {
private:
    Vector2 posicion;
    Vector2 velocidad;
    float radio;
    bool activa;

public:
    // Constructor
    Bola(float x, float y, float r, float vx = 0.0f, float vy = 0.0f) {
        posicion = { x, y };
        velocidad = { vx, vy };
        radio = r;
        activa = true;
    }
    
    // Métodos get/set para encapsulamiento
    Vector2 getPosicion() const { return posicion; }
    void setPosicion(Vector2 pos) { posicion = pos; }
    
    Vector2 getVelocidad() const { return velocidad; }
    void setVelocidad(Vector2 vel) { velocidad = vel; }
    
    float getRadio() const { return radio; }
    bool getActiva() const { return activa; }
    void setActiva(bool estado) { activa = estado; }
    
    // Actualizar posición y velocidad de la bola
    void Actualizar() {
        if (!activa) return;
        
        // Actualizar posición
        posicion.x += velocidad.x;
        posicion.y += velocidad.y;
        
        // Rebote en los bordes laterales
        if (posicion.x - radio <= 0) {
            posicion.x = radio;
            velocidad.x *= -1;
        }
        else if (posicion.x + radio >= anchoVentana) {
            posicion.x = anchoVentana - radio;
            velocidad.x *= -1;
        }
        
        // Rebote en el borde superior
        if (posicion.y - radio <= 0) {
            posicion.y = radio;
            velocidad.y *= -1;
        }
        
        // Limitar la velocidad máxima
        float velocidadMaxima = 6.0f;
        float velocidadActual = sqrt(velocidad.x * velocidad.x + velocidad.y * velocidad.y);
        if (velocidadActual > velocidadMaxima) {
            velocidad.x = (velocidad.x / velocidadActual) * velocidadMaxima;
            velocidad.y = (velocidad.y / velocidadActual) * velocidadMaxima;
        }
    }
    
    // Dibujar la bola
    void Dibujar() {
        if (activa) DrawCircleV(posicion, radio, RED);
    }
    
    // Lanzar la bola con una dirección específica
    void Lanzar(float direccion = 0.0f) {
        if (velocidad.x == 0 && velocidad.y == 0) {
            velocidad = { direccion * velocidadInicialBola, -velocidadInicialBola };
        }
    }
    
    // Duplicar la bola con ligeras variaciones en la velocidad
    Bola Duplicar() {
        Vector2 nuevaVelocidad = {
            velocidad.x * 0.9f + GetRandomValue(-50, 50) / 100.0f,
            velocidad.y * 0.9f + GetRandomValue(-50, 50) / 100.0f
        };
        return Bola(posicion.x, posicion.y, radio, nuevaVelocidad.x, nuevaVelocidad.y);
    }
};

// Clase Bloque
class Bloque {
private:
    Rectangle rectangulo;
    TipoBloque tipo;
    bool activo;
    
    // Comprobar si la colisión es en una esquina
    bool EsColisionEsquina(const Vector2& centroBola, const Vector2& puntoCercano) {
        return (puntoCercano.x == rectangulo.x || puntoCercano.x == rectangulo.x + rectangulo.width) &&
               (puntoCercano.y == rectangulo.y || puntoCercano.y == rectangulo.y + rectangulo.height);
    }
    
    // Corregir la posición de la bola después de una colisión
    void CorregirPosicionBola(Vector2& posBola, float radioBola, const Vector2& puntoCercano) {
        Vector2 direccion = { posBola.x - puntoCercano.x, posBola.y - puntoCercano.y };
        float magnitud = sqrt(direccion.x * direccion.x + direccion.y * direccion.y);
        
        if (magnitud > 0) {
            // Normalizar dirección
            direccion.x /= magnitud;
            direccion.y /= magnitud;
            
            // Aplicar corrección
            Vector2 posCorregida = {
                puntoCercano.x + direccion.x * (radioBola + 0.5f),
                puntoCercano.y + direccion.y * (radioBola + 0.5f)
            };
            posBola = posCorregida;
        }
    }
    
    // Limitar un valor entre un mínimo y un máximo
    float Limitar(float valor, float minimo, float maximo) {
        return valor < minimo ? minimo : (valor > maximo ? maximo : valor);
    }
    
public:
    // Constructor
    Bloque(int x, int y, TipoBloque t) {
        rectangulo = { (float)x, (float)y, (float)anchoBloque - 1, (float)altoBloque - 1 };
        tipo = t;
        activo = (t != VACIO);
    }
    
    // Métodos get/set
    Rectangle getRectangulo() const { return rectangulo; }
    TipoBloque getTipo() const { return tipo; }
    bool getActivo() const { return activo; }
    void setActivo(bool estado) { activo = estado; }
    
    // Dibujar el bloque
    void Dibujar() {
        if (!activo) return;
        
        Color colorDibujo;
        switch (tipo) {
            case BLOQUE_ROJO:
                colorDibujo = RED;
                break;
            case BLOQUE_AMARILLO:
                colorDibujo = YELLOW;
                break;
            case BLOQUE_GRIS:
                colorDibujo = GRAY;
                break;
            default:
                colorDibujo = WHITE;
        }
        DrawRectangleRec(rectangulo, colorDibujo);
    }
    
    // Comprobar colisión con la bola
    bool ComprobarColision(Bola& bola, bool& debeDuplicar) {
        if (!bola.getActiva() || !activo) return false;
        
        Vector2 posBola = bola.getPosicion();
        float radioBola = bola.getRadio();
        Vector2 velocidadBola = bola.getVelocidad();
        
        if (CheckCollisionCircleRec(posBola, radioBola, rectangulo)) {
            // Determinar el punto más cercano en el rectángulo a la bola
            float cercanoX = Limitar(posBola.x, rectangulo.x, rectangulo.x + rectangulo.width);
            float cercanoY = Limitar(posBola.y, rectangulo.y, rectangulo.y + rectangulo.height);
            Vector2 puntoCercano = { cercanoX, cercanoY };
            
            // Calcular la normal de la colisión
            Vector2 normal = {
                posBola.x - puntoCercano.x,
                posBola.y - puntoCercano.y
            };
            float distancia = sqrt(normal.x * normal.x + normal.y * normal.y);
            
            if (distancia <= radioBola) {
                if (tipo == BLOQUE_GRIS || EsColisionEsquina(posBola, puntoCercano)) {
                    // Normalizar la normal si la magnitud es mayor que 0
                    if (distancia > 0) {
                        normal.x /= distancia;
                        normal.y /= distancia;
                    } else {
                        normal = { 0, -1 };
                    }
                    
                    // Calcular vector de reflexión (V - 2(V·N)N)
                    float productoPunto = velocidadBola.x * normal.x + velocidadBola.y * normal.y;
                    Vector2 reflexion = {
                        velocidadBola.x - 2.0f * productoPunto * normal.x,
                        velocidadBola.y - 2.0f * productoPunto * normal.y
                    };
                    
                    bola.setVelocidad(reflexion);
                    CorregirPosicionBola(posBola, radioBola, puntoCercano);
                    bola.setPosicion(posBola);
                } else {
                    // Colisión simple: inversión de la componente vertical
                    velocidadBola.y *= -1.0f;
                    bola.setVelocidad(velocidadBola);
                }
                
                // Si es rojo o amarillo, se destruye
                if (tipo == BLOQUE_ROJO || tipo == BLOQUE_AMARILLO) {
                    activo = false;
                    
                    // Si es rojo, puede generar un duplicado de la bola
                    if (tipo == BLOQUE_ROJO && GetRandomValue(0, 100) < 40) { // 40% de probabilidad
                        debeDuplicar = true;
                    }
                }
                return true;
            }
        }
        return false;
    }
};

// Clase Paleta
class Paleta {
private:
    Rectangle rectangulo;
    float velocidad;
    
public:
    // Constructor
    Paleta() {
        rectangulo = { anchoVentana / 2 - 40, altoVentana - 30, 80, 10 };
        velocidad = 5.0f;
    }
    
    // Métodos get/set
    Rectangle getRectangulo() const { return rectangulo; }
    
    // Actualizar posición de la paleta
    void Actualizar() {
        if (IsKeyDown(KEY_LEFT)) rectangulo.x -= velocidad;
        if (IsKeyDown(KEY_RIGHT)) rectangulo.x += velocidad;
        
        // Limitar movimiento dentro de la ventana
        if (rectangulo.x < 0) {
            rectangulo.x = 0;
        } else if (rectangulo.x + rectangulo.width > anchoVentana) {
            rectangulo.x = anchoVentana - rectangulo.width;
        }
    }
    
    // Dibujar la paleta
    void Dibujar() {
        DrawRectangleRec(rectangulo, RAYWHITE);
    }
    
    // Comprobar colisión con la bola
    bool ComprobarColision(Bola& bola) {
        if (!bola.getActiva()) return false;
        
        Vector2 posBola = bola.getPosicion();
        float radioBola = bola.getRadio();
        Vector2 velocidadBola = bola.getVelocidad();
        
        if (CheckCollisionCircleRec(posBola, radioBola, rectangulo)) {
            velocidadBola.y *= -1;
            posBola.y = rectangulo.y - radioBola;
            
            // Ajustar dirección horizontal según punto de impacto
            float posImpacto = posBola.x - (rectangulo.x + rectangulo.width/2);
            posImpacto /= (rectangulo.width/2);
            velocidadBola.x += posImpacto * 2.0f;
            
            bola.setVelocidad(velocidadBola);
            bola.setPosicion(posBola);
            
            return true;
        }
        return false;
    }
    
    // Adjuntar la bola a la paleta
    void AdjuntarBola(Bola& bola) {
        Vector2 posBola = { rectangulo.x + rectangulo.width/2, rectangulo.y - bola.getRadio() };
        Vector2 velocidadBola = { 0, 0 };
        
        bola.setPosicion(posBola);
        bola.setVelocidad(velocidadBola);
    }
};

// Clase Juego (maneja toda la lógica del juego)
class Juego {
private:
    vector<Bloque> bloques;
    vector<Bola> bolas;
    Paleta paleta;
    int vidas;
    EstadoJuego estado;
    
    // Diseño del nivel usando una matriz (como vimos en clase)
    int nivelDiseno[filas][columnas] = {
        {1,1,1,1,1,1,1,1,2,1,1,1,1,1,3},
        {2,2,2,2,2,2,2,2,1,2,2,2,2,2,1},
        {1,1,1,3,1,2,1,1,2,1,1,1,1,1,2},
        {2,2,2,2,2,1,2,1,1,2,2,2,2,2,1},
        {1,1,1,1,3,2,2,2,1,2,2,1,1,1,3},
        {2,2,2,2,1,1,1,3,1,2,3,2,2,3,2},
        {2,2,3,1,3,1,1,3,1,0,3,1,1,1,1},
        {2,2,1,2,2,0,2,2,1,0,3,1,3,1,2},
        {2,2,1,1,3,0,0,1,1,0,1,1,1,1,1},
        {3,3,0,3,3,0,0,2,1,0,3,3,0,3,3},
        {0,0,0,0,1,0,0,0,0,0,2,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},
        {1,2,1,0,2,0,0,0,0,0,2,0,0,1,2},
        {3,3,3,3,3,0,0,0,0,0,3,3,3,3,3}
    };
    
public:
    // Constructor
    Juego() {
        IniciarJuego();
    }
    
    // Inicializar o reiniciar el juego
    void IniciarJuego() {
        // Limpiar los vectores (como vimos con vector en clase)
        bloques.clear();
        bolas.clear();
        
        // Crear bloques según el diseño de la matriz
        for (int fila = 0; fila < filas; fila++) {
            for (int columna = 0; columna < columnas; columna++) {
                TipoBloque tipo = static_cast<TipoBloque>(nivelDiseno[fila][columna]);
                bloques.emplace_back(columna * anchoBloque, fila * altoBloque, tipo);
            }
        }
        
        // Inicializar paleta
        paleta = Paleta();
        
        // Crear la bola inicial
        bolas.emplace_back(anchoVentana / 2.0f, altoVentana / 2.0f, 5.0f);
        paleta.AdjuntarBola(bolas[0]);
        
        // Configurar estado inicial
        vidas = 3;
        estado = INICIAL;
    }
    
    // Actualizar estado del juego
    void Actualizar() {
        // Actualizar la paleta
        paleta.Actualizar();
        
        // Estado INICIAL (bola esperando para ser lanzada)
        if (estado == INICIAL) {
            paleta.AdjuntarBola(bolas[0]);
            
            // Lanzar la bola cuando se presiona la tecla espacio
            if (IsKeyPressed(KEY_SPACE)) {
                float direccion = 0.0f;
                
                // Ajustar la dirección según las teclas presionadas
                if (IsKeyDown(KEY_LEFT)) direccion = -0.8f;
                else if (IsKeyDown(KEY_RIGHT)) direccion = 0.8f;
                
                bolas[0].Lanzar(direccion);
                estado = JUGANDO;
            }
        }
        
        // Estado JUGANDO
        if (estado == JUGANDO) {
            int bolasActivas = 0;
            vector<Bola> nuevasBolas;
            
            // Actualizar cada bola
            for (auto& bola : bolas) {
                if (!bola.getActiva()) continue;
                
                bola.Actualizar();
                paleta.ComprobarColision(bola);
                
                bool duplicarBola = false;
                
                // Comprobar colisiones con bloques
                for (auto& bloque : bloques) {
                    if (bloque.ComprobarColision(bola, duplicarBola)) {
                        if (duplicarBola && bolas.size() < 10) { // Limitar el número de bolas
                            nuevasBolas.push_back(bola.Duplicar());
                        }
                        break;
                    }
                }
                
                // Comprobar si la bola se perdió
                if (bola.getPosicion().y > altoVentana) {
                    bola.setActiva(false);
                } else {
                    bolasActivas++;
                }
            }
            
            // Añadir las nuevas bolas generadas
            for (auto& nuevaBola : nuevasBolas) {
                bolas.push_back(nuevaBola);
            }
            
            // Comprobar si se perdieron todas las bolas
            if (bolasActivas == 0) {
                vidas--;
                if (vidas > 0) {
                    bolas.clear();
                    bolas.emplace_back(anchoVentana / 2.0f, altoVentana / 2.0f, 5.0f);
                    paleta.AdjuntarBola(bolas[0]);
                    estado = INICIAL;
                } else {
                    estado = JUEGO_TERMINADO;
                }
            }
            
            // Comprobar victoria (todos los bloques rojos y amarillos destruidos)
            bool victoria = true;
            for (auto& bloque : bloques) {
                if ((bloque.getTipo() == BLOQUE_ROJO || bloque.getTipo() == BLOQUE_AMARILLO) && bloque.getActivo()) {
                    victoria = false;
                    break;
                }
            }
            
            if (victoria) {
                IniciarJuego();
            }
        }
        
        // Reiniciar juego con tecla R si está en estado de juego terminado
        if (estado == JUEGO_TERMINADO && IsKeyPressed(KEY_R)) {
            IniciarJuego();
        }
    }
    
    // Dibujar elementos del juego
    void Dibujar() {
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Dibujar bloques
        for (auto& bloque : bloques) {
            bloque.Dibujar();
        }
        
        // Dibujar paleta
        paleta.Dibujar();
        
        // Dibujar bolas
        for (auto& bola : bolas) {
            bola.Dibujar();
        }
        
        // Mostrar instrucciones según el estado del juego
        if (estado == INICIAL) {
            DrawText("PRESIONA ESPACIO PARA DISPARAR", 35, altoVentana - 40, 10, LIGHTGRAY);
            DrawText("USA FLECHAS PARA APUNTAR", 55, altoVentana - 60, 10, LIGHTGRAY);
        }
        else if (estado == JUEGO_TERMINADO) {
            DrawText("JUEGO TERMINADO - PRESIONA R PARA REINICIAR", 20, altoVentana / 2, 10, RED);
        }
        
        // Mostrar información de vidas y controles
        DrawText(TextFormat("VIDAS: %d", vidas), 10, altoVentana - 20, 10, LIGHTGRAY);
        DrawText("Flechas para mover", 150, altoVentana - 20, 10, LIGHTGRAY);
        
        EndDrawing();
    }
    
    // Métodos get/set para acceder a las propiedades privadas
    int getVidas() const { return vidas; }
    EstadoJuego getEstado() const { return estado; }
};

// Función principal
int main() {
    // Configurar flags de ventana antes de inicializar
    // No usar MSAA que puede causar problemas con OpenGL antiguo
    SetTraceLogLevel(LOG_WARNING);  // Reducir mensajes de log
    
    // Inicializar ventana
    InitWindow(anchoVentana, altoVentana, "Arkanoid - Estructura de Datos");
    SetTargetFPS(60);
    
    // Crear el juego
    Juego juego;
    
    // Bucle principal
    while (!WindowShouldClose()) {
        juego.Actualizar();
        juego.Dibujar();
    }
    
    // Cerrar ventana
    CloseWindow();
    return 0;
}