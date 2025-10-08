#ifndef CILINDER_HPP
#define CILINDER_HPP

#include "shapes/shape.hpp"
#include "vector.hpp"


namespace objects {

  extern int cilinder_count;

  class cilinder: public shape {
    double r, h;

  public:
    int id;
    
    cilinder(const double dx, const double dy, const double dz,
      const double dr, const double dh): shape{dx, dy, dz}, r{dr}, h{dh}, direction{1,0,0} {
    };

    render::vector direction;
  };

  extern std::vector<cilinder> cilinder_collection;
}

#endif // CILINDER_HPP
