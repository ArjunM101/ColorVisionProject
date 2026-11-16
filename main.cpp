
#include <iostream>
#include <cstdlib>
#include <vector>
#include <fstream>
using namespace std;

const int MIN_RGB = 0;
const int MAX_RGB = 255;
const int RGB_CHANNELS = 3;
const int RED = 0;
const int GREEN = 1;
const int BLUE = 2;
const int EASY_DIFFERENCE = 400;
const int MODERATE_DIFFERENCE = 150;
const int RED_GREEN_WARNING = 150;
const int COMPARE_COLORS = 1;
const int ACCESSIBILITY_INFO = 2;
const int EXIT_PROGRAM = 3;

bool validRgbValue(int value);
void saveComparison(vector<int>& scoreHistory, int difference,
                    bool possibleConfusion);

int main() {
  int choice;
  bool running = true;
  vector<int> scoreHistory;

  while (running) {
    cout << "\nColor Vision Palette Evaluator\n";
    cout << "1. Compare two colors\n";
    cout << "2. Color accessibility information\n";
    cout << "3. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {

      case COMPARE_COLORS: {
        int firstColor[RGB_CHANNELS];
        int secondColor[RGB_CHANNELS];
        int difference;
        bool validColors = true;

        cout << "\nEnter RGB values from 0 to 255.\n";

        cout << "Color 1 red: ";
        cin >> firstColor[RED];

        cout << "Color 1 green: ";
        cin >> firstColor[GREEN];

        cout << "Color 1 blue: ";
        cin >> firstColor[BLUE];

        cout << "Color 2 red: ";
        cin >> secondColor[RED];

        cout << "Color 2 green: ";
        cin >> secondColor[GREEN];

        cout << "Color 2 blue: ";
        cin >> secondColor[BLUE];

        // Check if all RGB values are valid
        for (int index = 0; index < RGB_CHANNELS; index++) {
          if (!validRgbValue(firstColor[index]) ||
              !validRgbValue(secondColor[index])) {
            validColors = false;
          }
        }

        if (!validColors) {
          cout << "Invalid RGB value. Values must be 0-255.\n";
        }
        else {
          int redGreenDifference;
          bool possibleConfusion;

          // Calculate simple RGB difference
          difference =
              abs(firstColor[RED] - secondColor[RED]) +
              abs(firstColor[GREEN] - secondColor[GREEN]) +
              abs(firstColor[BLUE] - secondColor[BLUE]);

          cout << "\nColor difference score: "
               << difference << "\n";

          if (difference >= EASY_DIFFERENCE) {
            cout << "Rating: Easy to distinguish\n";
          }
          else if (difference >= MODERATE_DIFFERENCE) {
            cout << "Rating: Moderately distinguishable\n";
          }
          else {
            cout << "Rating: Difficult to distinguish\n";
          }

          // Approximate red-green confusion by blending red and green
          redGreenDifference =
              abs((firstColor[RED] + firstColor[GREEN]) -
                  (secondColor[RED] + secondColor[GREEN])) +
              abs(firstColor[BLUE] - secondColor[BLUE]);

          possibleConfusion = redGreenDifference < RED_GREEN_WARNING;

          if (possibleConfusion) {
            cout << "Warning: These colors may be difficult "
                 << "to distinguish for some users.\n";
            cout << "Consider using labels, symbols, or "
                 << "patterns in addition to color.\n";
            cout << "Try blue (#0072B2) and orange (#E69F00) "
                 << "as an alternative.\n";
          }

          saveComparison(scoreHistory, difference, possibleConfusion);
          cout << "Comparisons this session: "
               << scoreHistory.size() << "\n";
        }

        break;
      }

      case ACCESSIBILITY_INFO:
        cout << "\nColor vision deficiency can make certain "
             << "colors difficult to distinguish.\n";
        cout << "Red-green color vision deficiency is the most "
             << "common type.\n";
        cout << "Important information should not rely only "
             << "on color.\n";
        cout << "Blue and orange are an example to test, but "
             << "no pair is safe in every situation.\n";
        break;

      case EXIT_PROGRAM:
        running = false;
        cout << "Exiting program.\n";
        break;

      default:
        cout << "Invalid menu choice.\n";
    }
  }

  return 0;
}

bool validRgbValue(int value) {
  return value >= MIN_RGB && value <= MAX_RGB;
}

void saveComparison(vector<int>& scoreHistory, int difference,
                    bool possibleConfusion) {
  fstream outputFile("color_comparisons.txt", ios::out | ios::app);

  scoreHistory.push_back(difference);

  if (outputFile.is_open()) {
    outputFile << "Score: " << difference
               << ", possible red-green confusion: "
               << (possibleConfusion ? "yes" : "no") << "\n";
    outputFile.close();
  }
  else {
    cout << "Warning: Could not save comparison to file.\n";
  }
}
