#include <GL/freeglut.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cmath>

#define Tela_Largura 1280
#define Tela_Altura 720
#define MAX_VIDAS 5
#define MAX_OBJETOS 10

typedef struct {
  float x;
  float y;
  float largura;
  float altura;
  int tipo;
  bool ativo;
} Objeto;

int tela = 0;

// ===== PLAYER =====
float PlayerLargura = 200.0;
float PlayerAltura = 30.0;
float PlayerX = 540.0;
float PlayerY = 40.0;
float PlayerSpeed = 5.5f;
bool MoveE = false;
bool MoveD = false;

// ===== JOGO =====
int vidas = 3;
int pontos = 0;

// ===== OBJETOS =====
float OBJLargura = 50.0;
float OBJAltura = 50.0;
float OBJSpeed = 2.0f;
Objeto objetos[MAX_OBJETOS];
int ObjetosAtivos = 0;
int SpawnDelay = 1000;
int SpawnTimer = 500;

void Inicializa(void);

// Texto
void DesenhaTexto(float x, float y, const char *string);
void DesenhaTextoCentralizado(float x, float y, const char *string);

// Fundo e Formas
void DesenhaFunddo(void);
void DesenhaCoracao(float x, float y, float scale);

// HUD
void DesenhaHUD(void);

// Player
void DesenhaPlayer(void);

// Objetos
void DesenhaObjeto(Objeto obj);
void DesenhaObjetos(void);
void PosicionaObjeto(int i);
void InicializaObjetos(void);
int MaxObjetosAtivos(void);
bool VerificaPosicaoObjeto(int i, float x);

// Chão
void DesenhaChao(void);

// Telas
void DesenhaPainelMenu(void);
void DesenhaMenu(void);
void DesenhaJogo(void);
void DesenhaGameOver(void);
void Desenha(void);

// Input
void Mouse(int botao, int estado, int x, int y);
void KeyDown(int key, int x, int y);
void KeyUp(int key, int x, int y);

// Atualizações
void AtualizaMovimento(int value);
void AtivaProximoObjeto(void);
void AtualizaObjetos(void);
void AtualizaObjetosTimer(int value);

void Inicializa (void){
  glClearColor(0.05f, 0.08f, 0.14f, 1.0f);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glMatrixMode(GL_PROJECTION);
  gluOrtho2D(0.0, Tela_Largura, 0.0, Tela_Altura);
}

// ========== texto ==========
void DesenhaTexto(float x, float y, const char *string){
  glRasterPos2f(x,y);
  while (*string){
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *string);
    string++;
  }
}

void DesenhaTextoCentralizado(float x, float y, const char *string){
  int largura = glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)string);
  DesenhaTexto(x - largura / 2.0f, y, string);
}

// ========== Fundo ==========

void DesenhaFunddo(void){
  glBegin(GL_QUADS);
    glColor3f(0.08f, 0.10f, 0.16f);
    glVertex2f(0.0f, Tela_Altura);
    glVertex2f(Tela_Largura, Tela_Altura);
    glColor3f(0.12f, 0.16f, 0.22f);
    glVertex2f(Tela_Largura, 0.0f);
    glVertex2f(0.0f, 0.0f);
  glEnd();

  glColor4f(0.55f, 0.70f, 0.92f, 0.08f);
  glLineWidth(1.0f);
  glBegin(GL_LINES);
    glVertex2f(80.0f, 640.0f);
    glVertex2f(320.0f, 640.0f);
    glVertex2f(920.0f, 520.0f);
    glVertex2f(1180.0f, 520.0f);
  glEnd();

  glPointSize(2.0f);
  glBegin(GL_POINTS);
    glColor4f(0.82f, 0.90f, 1.0f, 0.12f);
    glVertex2f(340.0f, 520.0f);
    glVertex2f(620.0f, 420.0f);
    glVertex2f(980.0f, 300.0f);
  glEnd();
  glPointSize(1.0f);
}

// ========== Desenha os corações da vida ==========

void DesenhaCoracao(float x, float y, float scale){
  float dx = 18.0f * scale;
  float dy = 16.0f * scale;

  float x0 = x;
  float y0 = y + dy * 0.25f;
  float x1 = x - dx * 0.4f;
  float y1 = y + dy * 0.6f;
  float x2 = x - dx * 0.8f;
  float y2 = y + dy * 0.15f;
  float x3 = x - dx * 0.45f;
  float y3 = y - dy * 0.45f;
  float x4 = x;
  float y4 = y - dy * 0.75f;
  float x5 = x + dx * 0.45f;
  float y5 = y - dy * 0.45f;
  float x6 = x + dx * 0.8f;
  float y6 = y + dy * 0.15f;
  float x7 = x + dx * 0.4f;
  float y7 = y + dy * 0.6f;

  glBegin(GL_TRIANGLES);
    glColor3f(0.92f, 0.34f, 0.48f);
    glVertex2f(x0, y0);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);

    glVertex2f(x0, y0);
    glVertex2f(x2, y2);
    glVertex2f(x4, y4);

    glVertex2f(x0, y0);
    glVertex2f(x4, y4);
    glVertex2f(x6, y6);

    glVertex2f(x0, y0);
    glVertex2f(x6, y6);
    glVertex2f(x7, y7);

    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);

    glVertex2f(x4, y4);
    glVertex2f(x5, y5);
    glVertex2f(x6, y6);
  glEnd();

  glColor3f(0.08f, 0.12f, 0.16f);
  glLineWidth(2.0f);
  glBegin(GL_LINES);
    glVertex2f(x0, y0); glVertex2f(x1, y1);
    glVertex2f(x1, y1); glVertex2f(x2, y2);
    glVertex2f(x2, y2); glVertex2f(x3, y3);
    glVertex2f(x3, y3); glVertex2f(x4, y4);
    glVertex2f(x4, y4); glVertex2f(x5, y5);
    glVertex2f(x5, y5); glVertex2f(x6, y6);
    glVertex2f(x6, y6); glVertex2f(x7, y7);
    glVertex2f(x7, y7); glVertex2f(x0, y0);
  glEnd();
  glLineWidth(1.0f);
}

// ========== Menu ==========

void DesenhaPainelMenu(void){
  glColor4f(0.10f, 0.12f, 0.18f, 0.96f);
  glBegin(GL_QUADS);
    glVertex2f(380.0f, 220.0f);
    glVertex2f(900.0f, 220.0f);
    glVertex2f(900.0f, 600.0f);
    glVertex2f(380.0f, 600.0f);
  glEnd();

  glColor3f(0.88f, 0.92f, 0.98f);
  DesenhaTextoCentralizado(640.0f, 550.0f, "MENU");

  glColor3f(0.22f, 0.50f, 0.78f);
  glBegin(GL_QUADS);
    glVertex2f(520.0f, 420.0f);
    glVertex2f(760.0f, 420.0f);
    glVertex2f(760.0f, 490.0f);
    glVertex2f(520.0f, 490.0f);
  glEnd();

  glColor3f(0.94f, 0.98f, 1.0f);
  DesenhaTextoCentralizado(640.0f, 455.0f, "Jogar");

  glColor3f(0.22f, 0.50f, 0.78f);
  glBegin(GL_QUADS);
    glVertex2f(520.0f, 320.0f);
    glVertex2f(760.0f, 320.0f);
    glVertex2f(760.0f, 390.0f);
    glVertex2f(520.0f, 390.0f);
  glEnd();

  glColor3f(0.94f, 0.98f, 1.0f);
  DesenhaTextoCentralizado(640.0f, 355.0f, "Sair");
}

// ========== Jogador ==========

void DesenhaPlayer(void){
  glColor3f(0.25f, 0.60f, 0.90f);
  glBegin(GL_QUADS);
    glVertex3f(PlayerX, PlayerY, 0);
    glVertex3f(PlayerX + PlayerLargura, PlayerY, 0);
    glVertex3f(PlayerX + PlayerLargura, PlayerY + PlayerAltura, 0);
    glVertex3f(PlayerX, PlayerY + PlayerAltura, 0);
  glEnd();
}

// ========== Objeto ==========

void DesenhaObjeto(Objeto obj){
  glBegin(GL_QUADS);
    if(obj.tipo == 0){
      glColor3f(0.28f, 0.62f, 0.88f);
    }else if(obj.tipo == 1){
      glColor3f(0.22f, 0.26f, 0.32f);
    }else if(obj.tipo == 2){
      glColor3f(0.86f, 0.74f, 0.42f);
    }else if(obj.tipo == 3){
      glColor3f(0.72f, 0.50f, 0.88f);
    }
    glVertex3f(obj.x, obj.y, 0);
    glVertex3f(obj.x + obj.largura, obj.y, 0);
    glVertex3f(obj.x + obj.largura, obj.y + obj.altura, 0);
    glVertex3f(obj.x, obj.y + obj.altura, 0);
  glEnd();
}

void DesenhaObjetos(void){
  for(int i = 0; i < MAX_OBJETOS; i++){
    if(objetos[i].ativo){
      DesenhaObjeto(objetos[i]);
    }
  }
}

int MaxObjetosAtivos(void){
  if(tela == 0){
    return 8;
  }

  int maxAtivos = 1;
  if(pontos >= 10) maxAtivos = 2;
  if(pontos >= 20) maxAtivos = 3;
  if(pontos >= 30) maxAtivos = 4;
  if(pontos >= 40) maxAtivos = 5;
  if(pontos >= 50) maxAtivos = 6;
  if(pontos >= 60) maxAtivos = 7;
  if(pontos >= 70) maxAtivos = 8;
  if(pontos >= 80) maxAtivos = 9;
  if(pontos >= 95) maxAtivos = 10;

  return maxAtivos;
}

// ========== Chão ==========

void DesenhaChao(void){
  glColor3f(0.10f, 0.12f, 0.16f);
  glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(Tela_Largura, 0.0f);
    glVertex2f(Tela_Largura, 14.0f);
    glVertex2f(0.0f, 14.0f);
  glEnd();

  glColor3f(0.20f, 0.48f, 0.78f);
  glBegin(GL_QUADS);
    glVertex2f(0.0f, 12.0f);
    glVertex2f(Tela_Largura, 12.0f);
    glVertex2f(Tela_Largura, 10.0f);
    glVertex2f(0.0f, 10.0f);
  glEnd();
}

// ========== HUD ==========

void DesenhaHUD(void){
  char texto[50];
  int vidasVisiveis = vidas;
  if(vidasVisiveis > MAX_VIDAS){
    vidasVisiveis = MAX_VIDAS;
  }

  glColor4f(0.10f, 0.12f, 0.16f, 0.96f);
  glBegin(GL_QUADS);
    glVertex2f(10.0f, 675.0f);
    glVertex2f(Tela_Largura - 10.0f, 675.0f);
    glVertex2f(Tela_Largura - 10.0f, 710.0f);
    glVertex2f(10.0f, 710.0f);
  glEnd();

  glColor3f(0.86f, 0.90f, 0.96f);
  sprintf(texto, "Vidas:");
  DesenhaTexto(20.0f, 692.0f, texto);

  for(int i = 0; i < vidasVisiveis; i++){
    DesenhaCoracao(90.0f + i * 38.0f, 700.0f, 0.8f);
  }

  glColor3f(0.86f, 0.90f, 0.96f);
  sprintf(texto, "Pontos: %d", pontos);
  DesenhaTexto(1040.0f, 692.0f, texto);
}

// ========== Cena do Jogo ==========

void DesenhaCenaJogo(void){
  DesenhaPlayer();
  DesenhaObjetos();
  DesenhaChao();
  DesenhaHUD();
}

// ========== Jogo ==========

void DesenhaJogo(void){
  glClear(GL_COLOR_BUFFER_BIT);
  DesenhaFunddo();
  DesenhaCenaJogo();
  glFlush();
}

// ========== Cena do Menu ==========

void DesenhaMenu(void){
  glClear(GL_COLOR_BUFFER_BIT);
  DesenhaFunddo();
  DesenhaObjetos();
  DesenhaChao();
  DesenhaPainelMenu();
}

// ========== Game Over ==========

void DesenhaGameOver(void){
  glClear(GL_COLOR_BUFFER_BIT);
  DesenhaFunddo();

  glColor4f(0.10f, 0.12f, 0.18f, 0.96f);
  glBegin(GL_QUADS);
    glVertex2f(380.0f, 220.0f);
    glVertex2f(900.0f, 220.0f);
    glVertex2f(900.0f, 600.0f);
    glVertex2f(380.0f, 600.0f);
  glEnd();

  glColor3f(0.88f, 0.92f, 0.98f);
  DesenhaTextoCentralizado(640.0f, 550.0f, "Game Over");

  char texto[50];
  sprintf(texto, "Pontos: %d", pontos);

  glColor3f(0.94f, 0.98f, 1.0f);
  DesenhaTextoCentralizado(640.0f, 460.0f, texto);

  glColor3f(0.22f, 0.50f, 0.78f);
  glBegin(GL_QUADS);
    glVertex2f(520.0f, 320.0f);
    glVertex2f(760.0f, 320.0f);
    glVertex2f(760.0f, 390.0f);
    glVertex2f(520.0f, 390.0f);
  glEnd();

  glColor3f(0.94f, 0.98f, 1.0f);
  DesenhaTextoCentralizado(640.0f, 355.0f, "Menu");
  
  glFlush();

}

// ========== Troca de Tela ==========

void Desenha(void){

  if(tela == 0){
    DesenhaMenu();
  }
  else if(tela == 1){
    DesenhaJogo();
  }else if(tela == 2){
    DesenhaGameOver();
  }

  glFlush();

}

// ========== Posição do Objeto ==========

bool VerificaPosicaoObjeto(int i, float x){
  for(int j = 0; j < MAX_OBJETOS; j++){
    if(j == i) continue;
    if(!objetos[j].ativo) continue;
    if(std::fabs(x - objetos[j].x) < 180.0f){
      return false;
    }
  }
  return true;
}

void PosicionaObjeto(int i){
  objetos[i].largura = OBJLargura;
  objetos[i].altura = OBJAltura;
  objetos[i].y = 600.0f;
  objetos[i].ativo = true;

  int tentativas = 0;
  float x;
  do {
    x = (float)(rand() % (Tela_Largura - (int)objetos[i].largura));
    tentativas++;
  } while(tentativas < 20 && !VerificaPosicaoObjeto(i, x));

  objetos[i].x = x;

  int Raridade = rand() % 100;

  if(Raridade < 90){
    objetos[i].tipo = 0;
  } else if(Raridade < 98){
    objetos[i].tipo = 1;
  } else if(Raridade < 99){
    objetos[i].tipo = 2;
  } else {
    objetos[i].tipo = 3;
  }
}

void InicializaObjetos(void){
  for(int i = 0; i < MAX_OBJETOS; i++){
    objetos[i].ativo = false;
  }

  ObjetosAtivos = 0;
  SpawnTimer = 0;
}

// ========== Mouse ==========

void Mouse(int botao, int estado, int x, int y){

  y = Tela_Altura - y;

  if(botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN){

    if(tela == 0){
      if(x > 520 && x < 760 && y > 420 && y < 490){
        tela = 1;

        InicializaObjetos();

        vidas = 3;
        pontos = 0;
      }
      else if(x > 520 && x < 760 && y > 320 && y < 390){
        exit(0);
      }
    }else if(tela == 2){
      if(x > 520 && x < 760 && y > 320 && y < 390){
        tela = 0;
        InicializaObjetos();
      }
    }
  }
}

// ========== Movimento do Player ==========

void KeyDown (int key, int x, int y){
  if(key == GLUT_KEY_RIGHT){
    MoveD = true;
  }
  if(key == GLUT_KEY_LEFT){
    MoveE = true;
  }
}

void KeyUp(int key, int x, int y){
  if(key == GLUT_KEY_RIGHT){
    MoveD = false;
  }
  if(key == GLUT_KEY_LEFT){
    MoveE = false;
  }
}

// ========= Atualiza o Movimento do Player ==========

void AtualizaMovimento(int value){
  if(tela == 1){
    if(MoveD){
      PlayerX += PlayerSpeed;
    }
    if(MoveE){
      PlayerX -= PlayerSpeed;
    }

    if(PlayerX < 0){
      PlayerX = 0;
    }
    if(PlayerX + PlayerLargura > Tela_Largura){
      PlayerX = Tela_Largura - PlayerLargura;
    }

    glutPostRedisplay();
  }

  glutTimerFunc(16, AtualizaMovimento, 0);
}

// ========== Animação do Objeto =========

void AtivaProximoObjeto(void){
  int maxAtivos = MaxObjetosAtivos();
  if(ObjetosAtivos >= maxAtivos){
    return;
  }

  for(int i = 0; i < MAX_OBJETOS; i++){
    if(!objetos[i].ativo){
      PosicionaObjeto(i);
      ObjetosAtivos++;
      return;
    }
  }
}

void AtualizaObjetos(void){
  for(int i = 0; i < MAX_OBJETOS; i++){
    if(!objetos[i].ativo){
      continue;
    }

    objetos[i].y -= OBJSpeed;

    if(objetos[i].y < 10.0f){
      if(tela == 1){
        if(objetos[i].tipo != 1){
          vidas --;
          if(vidas <= 0){
            tela = 2;
          }
        }
      }
      PosicionaObjeto(i);
    }

    if(tela == 1 && objetos[i].x < PlayerX + PlayerLargura && objetos[i].x + objetos[i].largura > PlayerX &&
      objetos[i].y < PlayerY + PlayerAltura && objetos[i].y + objetos[i].altura > PlayerY){

        switch(objetos[i].tipo){
          case 0:
            pontos ++;
            break;
          case 1:
            if(vidas > 0){
              vidas --;
              if(vidas <= 0){
                tela = 2;
              }
            }
            break;
          case 2:
            pontos += 5;
            break;
          case 3:
            if(vidas < MAX_VIDAS){
              vidas ++;
            }
            break;
        }

        PosicionaObjeto(i);
    }
  }
}

void AtualizaObjetosTimer(int value){

  if(tela == 0){
    SpawnDelay = 500;
  }

  else if(tela == 1){
    SpawnDelay = 2000;
  }

  if(tela == 0 || tela == 1){

    AtualizaObjetos();

    SpawnTimer += 16;

    if(SpawnTimer >= SpawnDelay){

      SpawnTimer -= SpawnDelay;

      AtivaProximoObjeto();
    }
  }

  glutPostRedisplay();

  glutTimerFunc(16, AtualizaObjetosTimer, 1);
}

// ========== Main ==========

int main(int argc, char** argv) { //usar sempre esse formato

 glutInit(&argc, argv);

 glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

 int screenW = glutGet(GLUT_SCREEN_WIDTH);
 int screenH = glutGet(GLUT_SCREEN_HEIGHT);
 glutInitWindowPosition((screenW - Tela_Largura) / 2, (screenH - Tela_Altura) / 2);
 glutInitWindowSize(Tela_Largura, Tela_Altura); //Tamanho da Janela

 glutCreateWindow("Jogo");

 srand((unsigned)time(NULL)); // Semente para gerar os tipos de objetos aleatórios a cada jogo

 glutDisplayFunc(Desenha);

 Inicializa();
 InicializaObjetos();

 glutTimerFunc(16, AtualizaObjetosTimer, 1);
 glutTimerFunc(16, AtualizaMovimento, 0);
 
 glutMouseFunc(Mouse);

 glutSpecialFunc(KeyDown);
 glutSpecialUpFunc(KeyUp);

 glutMainLoop();

}