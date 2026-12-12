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

Version 3.0 updates

This third iteration is massive for this color vision palette evaluating program. The program can now recommend alternative colors to users that will be more distinguishable directly based on the specific colors that the user inputs. This is Hughe because it essentially presents a precise solution to the users precise situation. Even more, the program is now HEX color recommendation ready and can recommend 5 separate specific HEX color alternatives allowing users to have an exact system to gauge exactly what the alternative color should be. All of this is done in accordance with the color confusion system and will only execute when it is deemed that users will have a hard time distinguishing with their current color selections. With all of this improvement to the recommendation system, naturally the program now has the ability to convert the user RGB input to a final HEX value recommendation once RGB comparisons are done.

Class implementations were made to make a huge portion of this possible. Private variabes red, green, as well as blue store RGB values all the while a constructor creates color objects with these values in addition to the 5 RGB colors embedded into the program. A differenceFrom() is what is driving the determination of the appropriate alternative to recommend to the user.

hexCode() is what is allowing for the final RGB color to end up being converted into a HEX code for the user to easily be able to interpret for their given alternative.

Through a new menu option users can view old comparisons that are all saved.

New input validation was added to the program rejecting things like letters, decimals, and invalid menu inputs.

## Developer

Arjun Minhas

## Example

To run the program, give the following commands:
When prompted enter 1 to compare colors, enter 2 for accessibility info, and 3 to quit the program.
