#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdio>
using namespace std;

const int LINHAS = 10;
const int COLUNAS = 20;

void setCursorPos(int x, int y) {
  COORD coord;
  coord.X = (SHORT)x;
  coord.Y = (SHORT)y;
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
  HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_CURSOR_INFO cursorInfo;
  GetConsoleCursorInfo(out, &cursorInfo);
  cursorInfo.bVisible = FALSE;
  SetConsoleCursorInfo(out, &cursorInfo);
}

void showCursor() {
  HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_CURSOR_INFO cursorInfo;
  GetConsoleCursorInfo(out, &cursorInfo);
  cursorInfo.bVisible = TRUE;
  SetConsoleCursorInfo(out, &cursorInfo);
}

void clearScreen() {
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  DWORD count;
  DWORD cellCount;
  COORD homeCoords = {0, 0};

  if (hOut == INVALID_HANDLE_VALUE) return;
  if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;
  cellCount = csbi.dwSize.X * csbi.dwSize.Y;
  if (!FillConsoleOutputCharacter(hOut, (TCHAR)' ', cellCount, homeCoords, &count)) return;
  if (!FillConsoleOutputAttribute(hOut, csbi.wAttributes, cellCount, homeCoords, &count)) return;
  SetConsoleCursorPosition(hOut, homeCoords);
}

void resetarJogo(int m[LINHAS][COLUNAS], const int m_inicial[LINHAS][COLUNAS],
                 int n[LINHAS][COLUNAS], const int n_inicial[LINHAS][COLUNAS],
                 int &andar, int &px, int &py) {
  for (int i = 0; i < LINHAS; i++) {
    for (int j = 0; j < COLUNAS; j++) {
      m[i][j] = m_inicial[i][j];
      n[i][j] = n_inicial[i][j];
    }
  }
  andar = 1;
  px = 1;
  py = 1;
}

int main() {
  // Enable ANSI/VT processing on Windows 11 terminal for colors
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD dwMode = 0;
  GetConsoleMode(hOut, &dwMode);
  dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
  SetConsoleMode(hOut, dwMode);

  hideCursor();

  const int m_inicial[LINHAS][COLUNAS] = {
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

  const int n_inicial[LINHAS][COLUNAS] = {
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
  resetarJogo(m, m_inicial, n, n_inicial, andar, px, py);

  char tela = 'm'; // 'm' = menu, 'c' = como jogar, 'j' = jogando

  while (true) {
    setCursorPos(0, 0);
    clearScreen();

    if (tela == 'm') {
      cout << "=== Labirinto Zicronico v1000 ===\n";
      cout << "(j) Jogar\n";
      cout << "(c) Como Jogar\n";
      cout << "(q) Sair\n";
      cout << ": ";

      char opcao = _getch();
      if (opcao == 'q' || opcao == 'Q') {
        break;
      } else if (opcao == 'j' || opcao == 'J') {
        resetarJogo(m, m_inicial, n, n_inicial, andar, px, py);
        tela = 'j';
      } else if (opcao == 'c' || opcao == 'C') {
        tela = 'c';
      }
      continue;
    }

    if (tela == 'c') {
      cout << "=== Como Jogar ===\n";
      cout << "Voce controla o @ no Andar 1 e precisa chegar na saida (S).\n";
      cout << "A saida fica em uma area isolada do Andar 1: use as escadas (E)\n";
      cout << "para subir ao Andar 2, atravessar o labirinto e descer por outra escada.\n\n";
      cout << "Controles:\n";
      cout << "  W - Cima\n";
      cout << "  A - Esquerda\n";
      cout << "  S - Baixo\n";
      cout << "  D - Direita\n\n";
      cout << "(m) Voltar ao menu  |  (j) Comecar o jogo\n";

      char opcao = _getch();
      if (opcao == 'm' || opcao == 'M') {
        tela = 'm';
      } else if (opcao == 'j' || opcao == 'J') {
        resetarJogo(m, m_inicial, n, n_inicial, andar, px, py);
        tela = 'j';
      }
      continue;
    }

    // Tela de jogo (tela == 'j')
    cout << "ANDAR ATUAL: " << andar << " de 2\n";
    cout << "Teclas: [W] Cima | [A] Esquerda | [S] Baixo | [D] Direita | [Q] Menu\n\n";

    for (int i = 0; i < LINHAS; i++) {
      for (int j = 0; j < COLUNAS; j++) {
        if (i == px && j == py) {
          cout << "@";
        } else {
          int celula = (andar == 1) ? m[i][j] : n[i][j];
          switch (celula) {
          case 0:
            cout << " ";
            break;
          case 1:
            printf("\033[0;44m");
            cout << " ";
            printf("\033[0m");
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
      }
      cout << endl;
    }

    cout << "\nLegenda: @ Jogador | E Escada | S Saida\n";

    char tecla = _getch();
    int nx = px;
    int ny = py;

    if (tecla == 'q' || tecla == 'Q') {
      tela = 'm';
      continue;
    } else if (tecla == 'w' || tecla == 'W') {
      nx--;
    } else if (tecla == 's' || tecla == 'S') {
      nx++;
    } else if (tecla == 'a' || tecla == 'A') {
      ny--;
    } else if (tecla == 'd' || tecla == 'D') {
      ny++;
    } else {
      continue;
    }

    if (nx >= 0 && nx < LINHAS && ny >= 0 && ny < COLUNAS) {
      int destino = (andar == 1) ? m[nx][ny] : n[nx][ny];

      if (destino != 1) {
        px = nx;
        py = ny;

        if (destino == 3) {
          andar = (andar == 1) ? 2 : 1;
        } else if (destino == 4 && andar == 1) {
          setCursorPos(0, 0);
          clearScreen();
          cout << "========================================\n";
          cout << "   PARABENS! VOCE ESCAPOU DO LABIRINTO! \n";
          cout << "========================================\n\n";
          cout << "Pressione qualquer tecla para voltar ao menu...";
          _getch();
          tela = 'm';
        }
      }
    }
  }

  showCursor();
  return 0;
}
