# Gorkanaut / Morkanaut Conversion

A custom-built Warhammer 40k Ork vehicle project based on a modified toy with extensive scratch-building using plasticard, sprue, and looted parts.

## Project Overview

This project involves converting a Grumblies toy into a Gorkanaut/Morkanaut with motorized movement, lighting, sound, and interactive controls.

## Features & Components

- **Arduino Nano** as the main controller
- **Servo motor** for Dino head mechanism (limited ~20° movement)
- **Red/Green LEDs** under the hood for lighting effects
- **Push buttons** for interaction
- **Mode selector switch** (Gork / Mork)
- **DFPlayer Mini + Speaker** for sound effects
- **Orange LED** as power/battery indicator
- Custom 3D-printed and scratch-built parts

## Current Status

- Physical build in progress (body panels, head mechanism, rivets)
- Electronics partially wired on back panel
- Power switch, orange LED, buttons, and mode switch connected
- Servo mounted and ready for testing
- Git repository initialized with basic structure

## Repository Structure

```
gorkamorkanaut/
├── arduino/       # Arduino sketches and libraries
├── docs/          # Wiring diagrams, BOM, notes
├── mechanical/    # 3D models and drawings
├── photos/        # Progress photos
└── README.md
```

## Workflow

This project uses a modern Git workflow:
- Changes are made on feature branches
- Pull Requests are used for review
- Commits are made with clear messages

## Contributing

This is primarily a solo project assisted by an AI agent (Hermes). All changes are tracked through GitHub for transparency and learning purposes.

## Required Libraries

This project uses the following Arduino libraries:

| Library                    | Purpose                  | Installation |
|---------------------------|--------------------------|--------------|
| **DFRobotDFPlayerMini**   | DFPlayer Mini control    | Install via Arduino Library Manager |
| **Servo**                 | Servo motor control      | Built into Arduino IDE |

### How to Install DFRobotDFPlayerMini

**Recommended method (Library Manager):**
1. Open the Arduino IDE
2. Go to **Sketch → Include Library → Manage Libraries...**
3. In the search bar, type: `DFRobotDFPlayerMini`
4. Find the library by **DFRobot** and click **Install**
5. Restart the Arduino IDE after installation

**Alternative method (Manual .zip install):**
1. Download the library from: https://github.com/DFRobot/DFRobotDFPlayerMini
2. In Arduino IDE, go to **Sketch → Include Library → Add .ZIP Library...**
3. Select the downloaded `.zip` file
4. Restart the Arduino IDE

**Note:** The `Servo` library is included by default in the Arduino IDE and does not need to be installed separately.

