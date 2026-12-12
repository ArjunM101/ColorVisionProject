#ifndef RGB_COLOR_H_
#define RGB_COLOR_H_

#include <string>

class RGBColor {
 private:
  int red;
  int green;
  int blue;

 public:
  RGBColor(int redValue, int greenValue, int blueValue);

  int differenceFrom(const RGBColor& other) const;
  int redGreenScore(const RGBColor& other) const;
  std::string hexCode() const;
};

#endif
