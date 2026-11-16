Colorvision project

## Description

**version 1.0**

My project compares colors using their RGB values to determine if it would be difficult to differentiate such colors as a red-green color deficient/blind person.

First, the user will the prompted to enter a small number of colors. For the colors,
the user will be prompted to enter the red, green, and blue values (RGB). 0 to 255
values accepted and values outside of this range will display an error message.
Next colors entered will be compared by calculating how different given RGB
values are. Difference scores will be calculated by the difference between several
red, green, and blue values. These values can be separated between output
categories that can be along the lines of easy, moderate, and difficult
distinguishability. User feedback can then be provided by recommending
increasing differences between values for better distinguishability

Version 2.0 updates

This update adds a feature than can check for confusions that red-green colorblind individuals may have with a simpler calculation. When the program deems that two colors may be difficult being distinguished, it will display warnings and recommend an alternative color combination that is found to be helpful; blue and orange. It additionally suggests the use of labels, symbols, patterns to improve accessibility.

Equally importantly, the program has been expanded on in that it tracks the number of two-color comparisons that have been made during a session. Furthermore, it saves these results into text file for future referencing.

On the backend, this program has been updated with its methodology of storing RGB values (arrays) and the tracking of the generated comparison score (vector) as well as checking value validity (functions) all with a file output (stream)

This version has the goal to improve color accessibility by aiding in users identifying color combinations that may be tricky all the while providing alternatives when needed.

## Developer

Arjun Minhas

## Example

To run the program, give the following commands:
When prompted enter 1 to compare colors, enter 2 for accessibility info, and 3 to quit the program.
