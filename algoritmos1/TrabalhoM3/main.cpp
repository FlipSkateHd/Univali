#include <iostream>   
#include <termios.h>
#include <unistd.h>
using namespace std;

/*Jogo feito com base nos arquivos modelo do professor Thiago Felski, e seguindo os requisitos do arquivo de descrição do trabalho.
 Feito por: Felipe Nogueira, Arthur Faria e Gustavo Alberton*/

/*
 *FEATURE:
 *
 corda desce mapa só se tiver em cima n
o mesmo lugar *   TECLA L
 * */

const int LINHAS = 10;
const int COLUNAS = 20;

int getch(void) {
  int ch;
  struct termios oldt;
  struct termios newt;
  tcgetattr(STDIN_FILENO, &oldt); // guarda as configurações antigas
  newt = oldt; // copia as configurações antigas para as novas
  newt.c_lflag &= ~(ICANON | ECHO); // faz uma mudança nas novas configurações
  tcsetattr(STDIN_FILENO, TCSANOW, &newt); // aplica as novas configurações
  ch = getchar();                          // pega a tecla
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // restaura as configurações antigas
  return ch;                               // retorna o caractere lido
}

void SetCursorPos(int XPos, int YPos) {
  printf("\033[%d;%dH", YPos + 1, XPos + 1);
}

int main() {
  printf("\033[?25l"); // código para desativar o cursor no console

  // 0 = chão | 1 = parede | 2 = jogador (@) | 3 = escada (E) | 4 = saída (S)
  // Escadas na mesma posição nos dois mapas: (3, 5) e (7, 14)
  const int m_base[LINHAS][COLUNAS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 4, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 3, 1, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 3, 0, 0, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };

  const int n_base[LINHAS][COLUNAS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 3, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 3, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };

  int m[LINHAS][COLUNAS];
  int n[LINHAS][COLUNAS];
  int andar = 1;
  int px = 1, py = 1;

  char x, y = 'm'; // 'm' = menu, 'c' = como jogar, 'j' = jogando

  while (true) {
    if (y == 'm') {
      SetCursorPos(0, 0);
      (void)system("clear");
      cout << "Labirinto Zicronico v1000\n";
      cout << "(j) Jogar  (c) Como Jogar  (q) Sair\n: ";
      y = getch();

      if (y == 'q') {
        break;
      } else if (y == 'j') {
        // Reseta os mapas e a posição inicial para nova partida
        for (int i = 0; i < LINHAS; i++) {
          for (int j = 0; j < COLUNAS; j++) {
            m[i][j] = m_base[i][j];
            n[i][j] = n_base[i][j];
          }
        }
        andar = 1;
        px = 1;
        py = 1;
        m[px][py] = 2;
      }
      SetCursorPos(0, 0);
      (void)system("clear");
      continue;
    }

    if (y == 'c') {
      SetCursorPos(0, 0);
      (void)system("clear");
      cout << "Voce controla o @ e precisa chegar na saida (S) no Andar 1.\n";
      cout << "Use as escadas (E) para subir ao Andar 2 e voltar ao Andar 1 e a corda (L) para descer do andar 2 para o 1.\n";
      cout << "Teclas: W (cima), A (esquerda), S (baixo), D (direita).\n";
      cout << "\n- Voltar ao menu (m)\n- Comecar o jogo (j)\n: ";
      y = getch();

      if (y == 'j') {
        for (int i = 0; i < LINHAS; i++) {
          for (int j = 0; j < COLUNAS; j++) {
            m[i][j] = m_base[i][j];
            n[i][j] = n_base[i][j];
          }
        }
        andar = 1;
        px = 1;
        py = 1;
        m[px][py] = 2;
      }
      SetCursorPos(0, 0);
      (void)system("clear");
      continue;
    }

    // Tela do jogo (y == 'j')
    cout << "ANDAR: " << andar << " | Movimento: W (cima) A (esq) S (baixo) D (dir) L (usar corda)\n";

    // Imprime a matriz do andar atual (mesma técnica do código base)
    if (andar == 1) {
      for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
          switch (m[i][j]) {
          case 0:
            cout << " ";
            break;
          case 1:
            printf("\033[0;44m"); // fundo do texto azul
            cout << " ";
            printf("\033[0m"); // todo texto normal
            break;
          case 2:
            cout << "@";
            break;
          case 3:
            cout << "E";
            break;
          case 4:
            cout << "S";
            break;
          default:
            cout << " ";
          }
        }
        cout << endl;
      }
    } else if (andar == 2) {
      for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
          switch (n[i][j]) {
          case 0:
            cout << " ";
            break;
          case 1:
            printf("\033[0;44m"); // fundo do texto azul
            cout << " ";
            printf("\033[0m"); // todo texto normal
            break;
          case 2:
            cout << "@";
            break;
          case 3:
            cout << "E";
            break;
          case 4:
            cout << "S";
            break;
          default:
            cout << " ";
          }
        }
        cout << endl;
      }
    }

    cout << "Aperte (q) para voltar ao menu.\n";

    // Atualiza jogador
    x = getch(); // pega a tecla
    switch (x) {
    case 'q':
      y = 'm';
      break;

    case 'w':
      if (andar == 1) {
        if (px - 1 >= 0 && m[px - 1][py] != 1) {
          m[px][py] = m_base[px][py]; // restaura o piso original (0 ou 3)
          px = px - 1;
          if (m[px][py] == 3) {
            andar = 2;
            n[px][py] = 2;
          } else if (m[px][py] == 4) {
            SetCursorPos(0, 0);
            (void)system("clear");
            cout << "PARABENS! VOCE VENCEU!\nPressione qualquer tecla para voltar ao menu...";
            getch();
            y = 'm';
          } else {
            m[px][py] = 2;
          }
        }
      } else if (andar == 2) {
        if (px - 1 >= 0 && n[px - 1][py] != 1) {
          n[px][py] = n_base[px][py]; // restaura o piso original (0 ou 3)
          px = px - 1;
          if (n[px][py] == 3) {
            andar = 1;
            m[px][py] = 2;
          } else {
            n[px][py] = 2;
          }
        }
      }
      break;

    case 's':
      if (andar == 1) {
        if (px + 1 < LINHAS && m[px + 1][py] != 1) {
          m[px][py] = m_base[px][py];
          px = px + 1;
          if (m[px][py] == 3) {
            andar = 2;
            n[px][py] = 2;
          } else if (m[px][py] == 4) {
            SetCursorPos(0, 0);
            (void)system("clear");
            cout << "PARABENS! VOCE VENCEU!\nPressione qualquer tecla para voltar ao menu...";
            getch();
            y = 'm';
          } else {
            m[px][py] = 2;
          }
        }
      } else if (andar == 2) {
        if (px + 1 < LINHAS && n[px + 1][py] != 1) {
          n[px][py] = n_base[px][py];
          px = px + 1;
          if (n[px][py] == 3) {
            andar = 1;
            m[px][py] = 2;
          } else {
            n[px][py] = 2;
          }
        }
      }
      break;

    case 'a':
      if (andar == 1) {
        if (py - 1 >= 0 && m[px][py - 1] != 1) {
          m[px][py] = m_base[px][py];
          py = py - 1;
          if (m[px][py] == 3) {
            andar = 2;
            n[px][py] = 2;
          } else if (m[px][py] == 4) {
            SetCursorPos(0, 0);
            (void)system("clear");
            cout << "PARABENS! VOCE VENCEU!\nPressione qualquer tecla para voltar ao menu...";
            getch();
            y = 'm';
          } else {
            m[px][py] = 2;
          }
        }
      } else if (andar == 2) {
        if (py - 1 >= 0 && n[px][py - 1] != 1) {
          n[px][py] = n_base[px][py];
          py = py - 1;
          if (n[px][py] == 3) {
            andar = 1;
            m[px][py] = 2;
          } else {
            n[px][py] = 2;
          }
        }
      }
      break;

    case 'd':
      if (andar == 1) {
        if (py + 1 < COLUNAS && m[px][py + 1] != 1) {
          m[px][py] = m_base[px][py];
          py = py + 1;
          if (m[px][py] == 3) {
            andar = 2;
            n[px][py] = 2;
          } else if (m[px][py] == 4) {
            SetCursorPos(0, 0);
            (void)system("clear");
            cout << "PARABENS! VOCE VENCEU!\nPressione qualquer tecla para voltar ao menu...";
            getch();
            y = 'm';
          } else {
            m[px][py] = 2;
          }
        }
      } else if (andar == 2) {
        if (py + 1 < COLUNAS && n[px][py + 1] != 1) {
          n[px][py] = n_base[px][py];
          py = py + 1;
          if (n[px][py] == 3) {
            andar = 1;
            m[px][py] = 2;
          } else {
            n[px][py] = 2;
          }
        }
      }
      break;
    case 'l':
      if(andar == 2){
        if(m[px][py] != 1){
        for (int i = 0; i < LINHAS; i++) {
          for (int j = 0; j < COLUNAS; j++) {
            m[i][j] = m_base[i][j];
            n[i][j] = n_base[i][j];
          }
        }

          andar = 1;

          m[px][py] = 2;
        }
      }
    }

    // coloca o cursor na posição inicial
    SetCursorPos(0, 0);
  }

  return 0;
}
