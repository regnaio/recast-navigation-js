#include "./Sample.cpp"

class Sample
{
public:
  static bool isectSegAABB(const float *sp, const float *sq,
                           const float *amin, const float *amax)
  {
    float tmin, tmax; // TODO: Return these values if needed
    return rcIsectSegAABB(sp, sq, amin, amax, tmin, tmax);
  }
};
