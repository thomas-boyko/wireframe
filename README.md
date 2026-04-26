# CPSC 453 W26 Assignment 3 Boilerplate
## Build instructions
Built on arch linux using cmake

## Keybinds
 - press r to initialise the curve/surface.
 - press the number keys to choose the mode:
    - 1 - Curve editor mode
    - 2 - 3d curve viewer mode
    - 3 - Surface of revolution mode
    - 4 - Tensor product surface mode
    - 5 - Tensor product noise mode
 - up/down keys control the subdivision levels

### Keybinds (Curve editor mode)
 - left click and drag on a control point while in the curve editor to move it. 
 - left click to create a new point at the current mouse position.
 - right click on a point to remove it
 - use the B key to switch between (B)ezier and (B)-spline curve types
 - use the C key to toggle (C)ontrol points and lines.

### Controls ( 3d modes)
 - left click and drag to change perspective
 - scroll to zoom in/out
 - press S to switch between a rotating camera and the user-controlled camera (the rotating camera is default)

### Wireframe Controls
- Press W to toggle the coloring of the wireframe

## Noise Mode Controls
- Press U/I to raise/lower the amplitude of noise
- Press O/P to raise/lower the base of the exponent used

## Code walkthrough
- I implemented the De Casteljau algorithm as suggested in the course notes. I made recursive calls on the curve, returning the appropriate convex combination of points.
- I tried to implement the bezier algorithms the same way that i would perform the "matrix" subdivision by hand, doing the two hard-coded multiplications at the beginning and end, and using a for loop to perform the repetitive even/odd row multiplications in the mddle. Fortunately the quadratic and cubic subdivisions were quite similar, with slightly different coefficients.
- After implementing both bezier subdivision masks, it was possible to divide the grid of points into curves in one direction, which i could store as a vector of Curve classes, each of which could be subdivided with one bezier method. Then they could be sampled in the other direction and subdivided that way.
- I did my best to implement the fractal nois bonus, but I felt it was a little unclear exactly how to implement the noise. It takes a bit of fiddling to get a "nice" looking noisy surface. Maybe my approach was too simple, but I simply calculated the midpoint of two points in the curve, and added a random value to its height (scaled by the base, amplitude, and depth according to the spec)

## AI Usage
I used Claude for code structure and to help in the early stages of designing OOP for the project. As well there were some logic errors  with wireframe drawing that needed fixing (eg, last loop of revolution surface not drawing)

# wireframe
