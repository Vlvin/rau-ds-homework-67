

#include <algorithm>
#include <cmath>
#include <vector>

template <typename numeric_t = double> class Vector3D {
public:
  Vector3D(numeric_t x = numeric_t(), numeric_t y = numeric_t(), numeric_t z = numeric_t()) : _x(x), _y(y), _z(z) {}

  numeric_t distanceTo(const Vector3D &other) const {
    numeric_t dx = other._x - _x;
    numeric_t dy = other._y - _y;
    numeric_t dz = other._z - _z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
  }

private:
  numeric_t _x, _y, _z;
};

template <typename T> class DistComparator {
public:
  bool operator()(const Vector3D<T> &l, const Vector3D<T> &r) const {
    return l.distanceTo(target) < r.distanceTo(target);
  }

private:
  Vector3D<T> target;
};

template <typename T = double>
std::vector<Vector3D<T>> findClosestVectors(std::vector<Vector3D<T>> vec, const Vector3D<T> &target, const int k) {
  std::sort(vec.begin(), vec.end(), DistComparator(target));

  if (vec.size() <= k)
    return vec;
  return std::vector<Vector3D<T>>(vec.begin(), vec.begin() + k);
}

int main() { Vector3D<double> a; }
