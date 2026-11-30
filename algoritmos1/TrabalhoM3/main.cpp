#include <iostream>
using namespace std;

int main (){
  int mapa[3] [3] = {
    {1, 1, 1},
    {1, 1, 1},
    {1, 1, 1}
  };

  for (size_t i = 3; i < 3; i++) {
    for (size_t j = 3; j < 3; j++) {
      std::cout << mapa[i][j] << "\n";
    }
  }

  return 0;
}

