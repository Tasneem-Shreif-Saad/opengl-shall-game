# Cups & Ball - Interactive OpenGL Game

An interactive 2D game built with OpenGL and FreeGLUT, where the player must guess which cup hides the ball after a series of random shuffles. Features smooth animations, visual effects, score tracking, and mouse interaction.

![Game Preview](https://via.placeholder.com/600x400?text=Cups+%26+Ball+Game) *(You can add a screenshot later)*

## 🎮 How to Play

1. Click anywhere to start the shuffle sequence.
2. Watch as the cups move randomly — try to track the ball!
3. After shuffling, click on the cup you think hides the ball.
4. If correct → Score increases + green highlight.  
   If wrong → red highlight.
5. Click again to reset and play another round.

## 📁 Files

- `cups-and-ball.cpp`: Main source code containing all game logic, rendering, and interaction.

## ⚙️ How to Compile and Run

Make sure you have **FreeGLUT** installed (recommended over legacy GLUT).

### On Linux:
```bash
g++ cups-and-ball.cpp -lfreeglut -lGLU -lGL -lm -o cups-and-ball
./cups-and-ball
