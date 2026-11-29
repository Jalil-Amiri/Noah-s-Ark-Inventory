# Changes — Percentage Health and Hunger Edition

## New: identify sick and hungry animals

1. Added a private `hunger` field (0–100), plus `getHunger()` and `needsFood()` functions to `class Animal`.
2. Every animal accumulates 10 hunger per month. At 50+, the inventory shows **NEEDS FOOD**. At 80+, lack of food also reduces health.
3. The inventory prints health, hunger, and clearly labeled **SICK**, **NEEDS FOOD**, or **LOW HEALTH** status.
4. Added menu option **9 — See who needs food or medicine**. This provides **separate lists of animal numbers** for sick animals and hungry animals.
5. The main menu and monthly report include counts of sick and hungry animals, so players know when care is needed.
6. The Feed and Medicine actions show the care report before asking for an animal number.
7. Feeding now directly reduces hunger and restores some health; medicine cures sickness but not hunger. The game refuses to waste medicine on healthy animals.
8. Increased supplies and scaled monthly resupply based on animal count to keep the 36-month goal achievable alongside the new hunger requirement.

## Save-system update

9. Save format updated from `NOAH_SAVE_V3` to `NOAH_SAVE_V4` to preserve **hunger for every animal**.
10. Older V2 and V3 save files remain supported. The program initializes missing hunger information to 0 for these older saves.
11. Manual Save/Load and autosave-on-Quit still work. No internet or cloud service is required.

## Original requirements maintained

- Uses **C++ classes**, private data members, public member functions and constructors.
- Starts with 12 animals (one male and one female of each of 6 species), all age 0.
- Births occur based on each female's age: 12 months for mammals, 6 for fish, 9 for birds.
- Maximum population 50; game ends if a species dies out or cannot reproduce; game is won at month 36 with viable populations.
- The causes of death, hunger thresholds, care rules, and supplies are original optional gameplay decisions **not specified by the professor**.

## This update: health and hunger percentages

- Inventory displays `Health: 85/100 (85%) | Hunger: 40/100 (40%)` beside every animal.
- Care report and urgent health warnings show `number/100` and percentage for each animal.
- Feeding and medicine confirmation messages display updated percentages.
- Added short explanations: **health 100% is best; hunger 0% is best**.
- The underlying health/hunger calculations and V4 save format are unchanged; existing saves remain compatible.
