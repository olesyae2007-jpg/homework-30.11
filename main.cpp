#include <cstddef>
#include <cassert>
#include <stdexcept>

namespace topit {
  struct p_t { int x, y; };

  bool operator==(p_t a, p_t b);
  bool operator!=(p_t a, p_t b);

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz);

  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
  };

  struct Rect: IDraw {
    Rect(p_t lb, p_t rt);
    p_t begin() const override;
    p_t next(p_t curr) const override;
   private:
    p_t lb_;
    p_t rt_;
  };
}

int main() {
  using topit::p_t;

  topit::IDraw* shp = new topit::Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    topit::points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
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
  delete [] rect[0];
  delete shp;
}

bool topit::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool topit::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

void topit::points(const IDraw& shp, p_t** pts, size_t& sz)
{
  const p_t start = shp.begin();
  size_t cap_res = 1, sz_res = 0;
  p_t* res = new p_t[cap_res];
  res[sz_res++] = start;

  p_t curr = shp.next(start);
  while (curr != start) {
    if (sz_res == cap_res) {
      try {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        delete [] res;
        throw;
      }
    }
    res[sz_res++] = curr;
    curr = shp.next(curr);
  }
  sz = sz_res;
  *pts = res;
}

topit::Pt::Pt(p_t t):
  a{t}
{}
topit::p_t topit::Pt::begin() const
{
  return a;
}
topit::p_t topit::Pt::next(p_t) const
{
  return a;
}

topit::Rect::Rect(p_t lb, p_t rt):
  lb_{lb},
  rt_{rt}
{
  if (rt.x <= lb.x || rt.y <= lb.y) {
    throw std::invalid_argument("bad rectangle corners");
  }
}
topit::p_t topit::Rect::begin() const
{
  return lb_;
}
topit::p_t topit::Rect::next(p_t curr) const
{
  if (curr.y == lb_.y && curr.x < rt_.x) {
    return p_t{curr.x + 1, curr.y};
  }
  if (curr.x == rt_.x && curr.y < rt_.y) {
    return p_t{curr.x, curr.y + 1};
  }
  if (curr.y == rt_.y && curr.x > lb_.x) {
    return p_t{curr.x - 1, curr.y};
  }
  return p_t{curr.x, curr.y - 1};
}
