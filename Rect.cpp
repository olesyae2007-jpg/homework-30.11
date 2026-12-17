
#include "topit.hpp"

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

char topit::Rect::glyph() const
{
  return '#';
}

const char* topit::Rect::color() const
{
  return "\033[32m";
}
