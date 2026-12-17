
#include "topit.hpp"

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

char topit::Pt::glyph() const
{
  return '*';
}

const char* topit::Pt::color() const
{
  return "\033[31m";
}
