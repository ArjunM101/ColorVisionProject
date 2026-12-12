#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

#include "RGBColor.h"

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
const int VIEW_COMPARISONS = 3;
const int EXIT_PROGRAM = 4;
const int ALTERNATIVE_COUNT = 5;
const string HISTORY_FILE = "color_comparisons.txt";

bool validRgbValue(int value);
bool readInteger(const string& prompt, int& value);
void suggestAlternative(const RGBColor& firstColor);
void saveComparison(vector<int>& scoreHistory, int difference,
                    bool possibleConfusion);
void viewSavedComparisons();

int main() {
  int choice;
  bool running = true;
  vector<int> scoreHistory;

  while (running) {
    cout << "\nColor Vision Palette Evaluator\n";
    cout << "1. Compare two colors\n";
    cout << "2. Color accessibility information\n";
    cout << "3. View saved comparisons\n";
    cout << "4. Exit\n";

    if (!readInteger("Enter your choice: ", choice)) {
      if (cin.eof()) {
        break;
      }
      cout << "Invalid menu choice. Enter a whole number.\n";
      continue;
    }

    switch (choice) {

      case COMPARE_COLORS: {
        int firstColor[RGB_CHANNELS];
        int secondColor[RGB_CHANNELS];
        int difference;
        bool validColors = true;

        cout << "\nEnter RGB values from 0 to 255.\n";

        if (!readInteger("Color 1 red: ", firstColor[RED]) ||
            !readInteger("Color 1 green: ", firstColor[GREEN]) ||
            !readInteger("Color 1 blue: ", firstColor[BLUE]) ||
            !readInteger("Color 2 red: ", secondColor[RED]) ||
            !readInteger("Color 2 green: ", secondColor[GREEN]) ||
            !readInteger("Color 2 blue: ", secondColor[BLUE])) {
          cout << "Invalid RGB input. Enter whole numbers from 0 to 255.\n";
          break;
        }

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
          RGBColor colorOne(firstColor[RED], firstColor[GREEN],
                            firstColor[BLUE]);
          RGBColor colorTwo(secondColor[RED], secondColor[GREEN],
                            secondColor[BLUE]);
          int redGreenDifference;
          bool possibleConfusion;

          difference = colorOne.differenceFrom(colorTwo);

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

          redGreenDifference = colorOne.redGreenScore(colorTwo);
          possibleConfusion = redGreenDifference < RED_GREEN_WARNING;

          if (possibleConfusion) {
            cout << "Warning: These colors may be difficult "
                 << "to distinguish for some users.\n";
            cout << "Consider using labels, symbols, or "
                 << "patterns in addition to color.\n";
            suggestAlternative(colorOne);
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
        cout << "Suggested colors are examples to test, not a "
             << "guarantee of accessibility.\n";
        break;

      case VIEW_COMPARISONS:
        viewSavedComparisons();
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

bool readInteger(const string& prompt, int& value) {
  string input;
  istringstream inputStream;
  char extraCharacter;

  cout << prompt;
  if (!getline(cin, input)) {
    return false;
  }

  inputStream.str(input);
  if (!(inputStream >> value) || (inputStream >> extraCharacter)) {
    return false;
  }

  return true;
}

void suggestAlternative(const RGBColor& firstColor) {
  RGBColor alternatives[ALTERNATIVE_COUNT] = {
      RGBColor(0, 114, 178),
      RGBColor(230, 159, 0),
      RGBColor(0, 158, 115),
      RGBColor(204, 121, 167),
      RGBColor(240, 228, 66)
  };
  string alternativeNames[ALTERNATIVE_COUNT] = {
      "blue", "orange", "greenish blue", "purple", "yellow"
  };
  int bestIndex = 0;
  int bestScore = alternatives[0].redGreenScore(firstColor);

  for (int index = 1; index < ALTERNATIVE_COUNT; index++) {
    int candidateScore = alternatives[index].redGreenScore(firstColor);

    if (candidateScore > bestScore) {
      bestScore = candidateScore;
      bestIndex = index;
    }
  }

  cout << "Try replacing color 2 with " << alternativeNames[bestIndex]
       << " (" << alternatives[bestIndex].hexCode() << ").\n";
  cout << "This is a candidate to test, not a guaranteed safe pair.\n";
}

void saveComparison(vector<int>& scoreHistory, int difference,
                    bool possibleConfusion) {
  fstream outputFile(HISTORY_FILE, ios::out | ios::app);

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

void viewSavedComparisons() {
  fstream inputFile(HISTORY_FILE, ios::in);
  string line;
  bool foundResults = false;

  if (!inputFile.is_open()) {
    cout << "No saved comparisons found.\n";
    return;
  }

  while (getline(inputFile, line)) {
    cout << line << "\n";
    foundResults = true;
  }

  if (!foundResults) {
    cout << "No saved comparisons found.\n";
  }

  inputFile.close();
}
