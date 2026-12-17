
#include "topit.hpp"
#include <cassert>
#include <iostream>

int main()
{
  using topit::p_t;

  topit::IDraw* shp = new topit::Pt(p_t{1, 2});

  p_t* dots[1] = {};
  std::size_t sz = 0;

  try {
    topit::points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }

  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");

  delete[] dots[0];

  // Отображение точки
  topit::draw(*shp);

  delete shp;

  try {
    shp = new topit::Rect(p_t{0, 0}, p_t{2, 2});
  } catch (...) {
    return 1;
  }

  p_t* rect[1] = {};
  sz = 0;

  try {
    topit::points(*shp, rect, sz);
  } catch (...) {
    delete shp;
    return 1;
  }

  assert(sz == 8 && "bad points extraction for Rect");
  assert((rect[0][0] == p_t{0, 0}) && "bad point 0");
  assert((rect[0][1] == p_t{1, 0}) && "bad point 1");
  assert((rect[0][2] == p_t{2, 0}) && "bad point 2");
  assert((rect[0][3] == p_t{2, 1}) && "bad point 3");
  assert((rect[0][4] == p_t{2, 2}) && "bad point 4");
  assert((rect[0][5] == p_t{1, 2}) && "bad point 5");
  assert((rect[0][6] == p_t{0, 2}) && "bad point 6");
  assert((rect[0][7] == p_t{0, 1}) && "bad point 7");

  delete[] rect[0];

  topit::draw(*shp);

  delete shp;

  return 0;
}
