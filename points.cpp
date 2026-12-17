
#include "topit.hpp"
#include <iostream>

bool topit::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}

bool topit::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

void topit::points(const IDraw& shp, p_t** pts, std::size_t& sz)
{
  const p_t start = shp.begin();

  std::size_t cap_res = 1;
  std::size_t sz_res = 0;

  p_t* res = new p_t[cap_res];

  try {
    res[sz_res++] = start;

    p_t curr = shp.next(start);

    while (curr != start) {
      if (sz_res == cap_res) {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete[] res;
        res = tmp;
        cap_res *= 2;
      }

      res[sz_res++] = curr;
      curr = shp.next(curr);
    }
  } catch (...) {
    delete[] res;
    throw;
  }

  sz = sz_res;
  *pts = res;
}

void topit::draw(const IDraw& shp)
{
  const IVisual* visual = dynamic_cast<const IVisual*>(&shp);

  if (visual == nullptr) {
    throw std::invalid_argument("figure has no visual interface");
  }

  p_t* pts = nullptr;
  std::size_t sz = 0;

  points(shp, &pts, sz);

  for (std::size_t i = 0; i < sz; ++i) {
    std::cout << visual->color()
              << visual->glyph()
              << "\033[0m"
              << " (" << pts[i].x << ", " << pts[i].y << ")"
              << '\n';
  }

  delete[] pts;
}
