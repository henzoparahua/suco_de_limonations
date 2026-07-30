// https://www.codewars.com/kata/65ba420888906c1f86e1e680
// Given two vectors, find if they are collinear.
// C++26
#include <iostream>

bool collinearity(int x1, int y1, int x2, int y2) {
  int cross_product{x1 * y2 - y1 * x2};
  if (cross_product != 0)
    return false;
  return true;
};

int main() {
  int x1, y1, x2, y2;
  std::cout << "Digita ai o x1, bobão: ";
  std::cin >> x1;
  std::cout << std::endl << "Digita ai o y1, otário: ";
  std::cin >> y1;
  std::cout << std::endl << "Digita ai o x2 agora, pufavo: ";
  std::cin >> x2;
  std::cout << std::endl << "Digita por ultimo o y2, senão... ";
  std::cin >> y2;

  bool visi{collinearity(x1, y1, x2, y2)};
  if (visi) {
    std::cout << std::endl << "São colineares, mané.";
  } else {
    std::cout << std::endl
              << "A galera do rock invadiu a av. paulista, faça algo.";
  };
}
