#include "RGBColor.h"

#include <cstdlib>
#include <iomanip>
#include <sstream>

RGBColor::RGBColor(int redValue, int greenValue, int blueValue)
    : red(redValue), green(greenValue), blue(blueValue) {
}

int RGBColor::differenceFrom(const RGBColor& other) const {
  return abs(red - other.red) +
         abs(green - other.green) +
         abs(blue - other.blue);
}

int RGBColor::redGreenScore(const RGBColor& other) const {
  return abs((red + green) - (other.red + other.green)) +
         abs(blue - other.blue);
}

std::string RGBColor::hexCode() const {
  std::ostringstream output;

  output << "#" << std::uppercase << std::hex << std::setfill('0')
         << std::setw(2) << red
         << std::setw(2) << green
         << std::setw(2) << blue;
  return output.str();
}
