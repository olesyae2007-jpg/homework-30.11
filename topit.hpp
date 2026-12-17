
#ifndef TOPIT_HPP
#define TOPIT_HPP

#include <cstddef>
#include <stdexcept>

namespace topit {

  struct p_t {
    int x, y;
  };

  bool operator==(p_t a, p_t b);
  bool operator!=(p_t a, p_t b);

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  // Интерфейс внешнего вида фигур
  struct IVisual {
    virtual char glyph() const = 0;
    virtual const char* color() const = 0;
    virtual ~IVisual() = default;
  };

  template<class T>
  T* extend(const T* a, std::size_t sz, std::size_t d) {
    T* r = new T[sz + d];

    try {
      for (std::size_t i = 0; i < sz; ++i) {
        r[i] = a[i];
      }
    } catch (...) {
      delete[] r;
      throw;
    }

    return r;
  }

  void points(const IDraw& shp, p_t** pts, std::size_t& sz);
  void draw(const IDraw& shp);

  struct Pt : IDraw, IVisual {
    explicit Pt(p_t t);

    p_t begin() const override;
    p_t next(p_t curr) const override;

    char glyph() const override;
    const char* color() const override;

  private:
    p_t a;
  };

  struct Rect : IDraw, IVisual {
    Rect(p_t lb, p_t rt);

    p_t begin() const override;
    p_t next(p_t curr) const override;

    char glyph() const override;
    const char* color() const override;

  private:
    p_t lb_;
    p_t rt_;
  };

}

#endif
