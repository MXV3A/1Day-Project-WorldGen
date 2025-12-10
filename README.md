![World Generator](./img/Title.png)
A single day project trying to build a very simple random world generator and a program to show the generated word. Playing around with different noise generation algorithms.  
![World Generator](./img/Worldgen.gif)
### Tools
- Rendering is done using SDML & C++
- Noise is created using FastNoiseLite
- Tiles are self drawn
![Tileset Used](./img/Tileset_used.png)
### Features
- Randomly generated world map
- Arrow keys for moving, mouse wheel for zooming
- Minimap in the top left with camera position
### Experiments
1. Pure random noise creates a very ugly map, but it's the simplest
![Random Noise Map](./img/Random_noise.png)
2. Perlin noise (gradients on a grid with sin/cos interpolations is a lot better
![Perlin Noise Map](./img/Perlin_noise.png)
3. Multiple layers of different noise (0.1 perlin, 0.05 perlin, random noise for variations) creates the best maps
![Layer Noise Map](./img/Layer_noise.png)
4. Rivers & Seas using perlin noise variants (absolute perlin noise for rivers, small perlin noise for seas)
![Rivers and Seas Map](./img/Rivers_Seas_noise.png)
### Future Experiments
- Collapse Wave Function for more variety
- Bezier Curves for nicer Rivers or Roads
- Create Towns or Castles
- Clean Up Code (but this can always be done)