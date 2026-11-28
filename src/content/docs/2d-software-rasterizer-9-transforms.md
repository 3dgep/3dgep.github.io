---
title: "2D Software Rasterizer Part 9: Transforms and a 2D Camera"
description: "Move, turn, scale and mirror shapes with 3 by 3 matrices in homogeneous coordinates, combine them in the right order, turn objects around a pivot, build parent-child hierarchies, undo a transform with its inverse, and look at a world that's larger than the screen through a 2D camera."
slug: 2d-software-rasterizer-9-transforms
lastUpdated: 2026-11-28
---

In [part 8](/2d-software-rasterizer-8-blending/), we made colors transparent. But everything we draw is still placed in the pixel coordinates of the screen. To turn a sprite in part 7, we worked out the corners of a turned rectangle by hand, and a game world that's larger than the screen was out of reach. In this part, we describe where things are, how they're turned and how large they are with *transforms*, and we look at the world through a *camera* that can move, turn and zoom.

In this part, you will:

1. learn why 2D transforms use 3 by 3 matrices, with *homogeneous coordinates*,
2. build translation, rotation and scale matrices, and combine them,
3. see why the order of the transforms matters, and turn objects around a *pivot*,
4. use the *determinant* to see when a transform mirrors, and the *inverse* to undo a transform,
5. build *hierarchies*, where children move along with their parents,
6. add a 2D camera with a *view matrix*, and find the point of the world under the mouse,
7. and read keys that are held down, and the mouse wheel.

At the end of this part, your program shows this:

<iframe class="embed embed-rast" src="/demos/2d-software-rasterizer-9-transforms/index.html" title="A platformer world of 320 by 180 pixels, scaled up four times, seen through a camera: a grassy ground with trees, a yellow block that turns with four coins circling around it, a Ferris wheel whose four gondolas stay level, and a character that walks back and forth. A yellow square outlines the tile under the mouse." loading="lazy" allowfullscreen></iframe>

<div class="caption">

Click the demo first, so that it gets the keys. Move the camera with the arrow keys or <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd>, turn it with <kbd>Q</kbd> and <kbd>E</kbd>, zoom with the mouse wheel, and reset it with <kbd>R</kbd>. <kbd>F1</kbd> shows the grid of the world and the axes of the objects, <kbd>F2</kbd> turns on back-face culling, and <kbd>F3</kbd> makes the camera follow the character.

</div>

The code for this part is at the [`part-09-transforms`](https://github.com/3dgep/2d-software-rasterizer/tree/part-09-transforms) tag of the [2d-software-rasterizer](https://github.com/3dgep/2d-software-rasterizer) repository. You can also see [everything that changed since part 8](https://github.com/3dgep/2d-software-rasterizer/compare/part-08-blending...part-09-transforms).

## Spaces

In part 2, we met two *spaces*, the pixels of the surface and the pixels of the window, and we promised a third one. A space is a set of coordinates with an origin and two axes. The same point has different coordinates in different spaces, and a *transform* converts the coordinates of one space to another.

A game has at least three spaces.

- **Local space** (or *object space*) is the space of one object. The coordinates of a sprite go from $(0, 0)$ at its top-left corner to its width and height at its bottom-right corner, wherever the sprite ends up.
- **World space** is the space of the game. The ground, the trees and the characters all have their positions in the world. The world can be much larger than the screen.
- **Screen space** is the space of the pixels of the surface, where the rasterizer draws.

To draw an object, we transform its corners from local space to world space, and then from world space to screen space. The first transform places the object in the world. The second one is the camera, and it's the same for every object.

## Transforms as Matrices

Three kinds of transforms cover almost everything a 2D game needs. A *translation* moves a point, a *rotation* turns it around the origin, and a *scale* makes it larger or smaller. We want to describe all three, and any combination of them, in one way.

### Rotation and Scale

A rotation by an angle $\theta$ turns the point $(x, y)$ into

$$
\begin{aligned}
x' &= x \cos\theta - y \sin\theta \\
y' &= x \sin\theta + y \cos\theta
\end{aligned}
$$

That's a matrix times a vector [\[1\]](#cite-1):

$$
\begin{pmatrix} x' \\ y' \end{pmatrix} =
\begin{pmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{pmatrix}
\begin{pmatrix} x \\ y \end{pmatrix}
$$

In math, the y-axis points up, and a positive angle turns counter-clockwise. On the screen, the y-axis points down, so the same matrix turns clockwise, as we see it. Part 7 already turned its key this way.

The columns of the matrix tell us what it does [\[2\]](#cite-2). The first column is where the x-axis $(1, 0)$ ends up, and the second column is where the y-axis $(0, 1)$ ends up. Every other point follows, because $(x, y)$ is $x$ times the x-axis plus $y$ times the y-axis.

A scale by $s_x$ along the x-axis and $s_y$ along the y-axis is a matrix too:

$$
\begin{pmatrix} x' \\ y' \end{pmatrix} =
\begin{pmatrix} s_x & 0 \\ 0 & s_y \end{pmatrix}
\begin{pmatrix} x \\ y \end{pmatrix}
$$

A scale of 2 makes the object twice as large, and a scale of $\frac{1}{2}$ half as large. A negative scale *mirrors* it. With $s_x = -1$, the x-axis points to the left, so the object is flipped from left to right. That's how a character that walks to the left can walk to the right with the same sprite.

### Homogeneous Coordinates

A translation by $(t_x, t_y)$ is just an addition:

$$
\begin{aligned}
x' &= x + t_x \\
y' &= y + t_y
\end{aligned}
$$

No 2 by 2 matrix can do this, because a 2 by 2 matrix always keeps the origin $(0, 0)$ where it is. The trick is to add a third coordinate, called $w$, which is always 1 for a point [\[3\]](#cite-3) [\[4\]](#cite-4). The point $(x, y)$ becomes the column vector $(x, y, 1)$, and the translation becomes a 3 by 3 matrix:

$$
\begin{pmatrix} x' \\ y' \\ 1 \end{pmatrix} =
\begin{pmatrix} 1 & 0 & t_x \\ 0 & 1 & t_y \\ 0 & 0 & 1 \end{pmatrix}
\begin{pmatrix} x \\ y \\ 1 \end{pmatrix}
$$

Multiply it out, and the third column adds $t_x \cdot 1$ and $t_y \cdot 1$ to the point. The rotation and the scale get a third row and column too, with a 1 in the corner, so they leave $w$ alone. These matrices, whose last row is $(0, 0, 1)$, are the *affine* transforms [\[5\]](#cite-5). They keep straight lines straight and parallel lines parallel, so a rectangle can become a parallelogram, but never a trapezoid.

A *direction*, like the velocity of a character or an axis of an object, isn't a position. Moving it makes no sense. A direction gets $w = 0$, so the third column has no effect on it, and only the rotation and the scale change it.

### Combining Transforms

To scale a point and then turn it, we multiply it by the scale matrix $S$, and the result by the rotation matrix $R$. That's $R \, (S \, p)$, and because the matrix product is associative, it's the same as $(R \, S) \, p$ [\[6\]](#cite-6). The product $R \, S$ is one matrix that does both, and that's the real power of matrices. Any number of transforms combine into a single 3 by 3 matrix, and transforming a point with it always costs the same few multiplications.

With column vectors, as here, the matrix that's closest to the point transforms first, so a product is read from right to left. In $T \, R \, S$, the point is scaled first, then turned, then moved. Some libraries, like DirectXMath, use row vectors instead, $p' = p \, M$, and then a product is read from left to right [\[7\]](#cite-7). GLM, like most math books, uses column vectors [\[8\]](#cite-8). Both work. The matrices of one are the *transposes* of the other, and it only matters that you know which one you use.

### Order Matters

Matrix multiplication isn't commutative, $R \, T$ is not $T \, R$. Moving an object first and then turning it turns the moved object around the origin of the world, like a stone on a string. Turning it first and then moving it turns the object around its own origin, which is almost always what we want.

The order that places an object in the world is *scale, rotate, translate*, or $T \, R \, S$. Try the other orders in this demo. Drag over the grid to move the position, and watch the dashed outlines of the steps in between:

<iframe class="embed embed-demo embed-transform-order" src="/demos/transform-order.html" title="An interactive demo of the order of transforms: a letter F on a grid, with the origin of the world in the top-left corner. Menus choose the order of translation, rotation and scale, and the pivot, sliders set the rotation and the scale, and dragging over the grid moves the position. Dashed outlines show the shape after each step, and the panel shows the matrix, its determinant, and whether the pivot lands on the position." loading="lazy" allowfullscreen></iframe>

Only $T \, R \, S$ puts the pivot, the yellow dot, on the position, the yellow cross. With $R \, T \, S$, the rotation swings the moved shape around the origin of the world.

### The Pivot

The rotation and the scale happen around the origin of the object's local space. For a sprite, that's its top-left corner. A key should turn around its center, and a character should be scaled from its feet, so that it keeps standing on the ground. The point that an object turns and scales around is its *pivot*.

To turn around the pivot $c$, we first move the pivot to the origin, then scale and turn, and then move the pivot to where the object should be:

$$
M = T(\text{position}) \; R(\theta) \; S(s_x, s_y) \; T(-c)
$$

The position is where the pivot ends up in the world. That's the matrix of part 7's `TurnedCorners`, for any pivot, any scale, and in a form that we can combine with other transforms.

## A 3 by 3 Matrix

The matrix is a new struct in `rast/include/rast/Mat3.hpp`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L11-L25"
```

The nine elements are stored row by row in a `std::array`, and a default `Mat3` is the *identity*, the matrix that changes nothing. C++23 lets `operator[]` take more than one argument, so an element is `m[row, column]`, like in the math, and like the `pixels[x, y]` of the surface's `std::mdspan` [\[9\]](#cite-9) [\[10\]](#cite-10). The subscripts are `std::size_t`, the type that `std::array` indexes with.

The identity and the translation are `constexpr`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L27-L36"
```

The double braces initialize the struct and its array, which is an *aggregate* inside an aggregate. The empty `//` comments at the ends of the lines keep a code formatter from joining the rows, so the code looks like the matrix.

The rotation is the only factory that isn't `constexpr`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L38-L40"
```

The header only declares it. `std::sin` and `std::cos` can't be evaluated at compile time in C++23 [\[11\]](#cite-11) [\[12\]](#cite-12), so the rotation can't be `constexpr`, and its body doesn't need to be in the header.

The rotation is in a new source file, `rast/src/Mat3.cpp`:

```cpp source="2d-software-rasterizer-part-09/rast/src/Mat3.cpp#L1-L15"
```

The first column is $(\cos\theta, \sin\theta)$, where the x-axis goes, and the second column is $(-\sin\theta, \cos\theta)$, where the y-axis goes.

The scale is back in the header:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L42-L48"
```

The scale factors are on the diagonal. A negative one mirrors.

The product of two matrices multiplies each row of `a` with each column of `b`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L50-L62"
```

`operator*` is a *friend* that's defined inside the struct. It's still a free function, with both matrices as arguments, but it can only be found through a `Mat3` argument (it's a *hidden friend*), which keeps it out of the way of every other `operator*` [\[13\]](#cite-13). The product does `b` first and then `a`, like the math.

Transforming a point and a direction is the multiplication with $w = 1$ and $w = 0$:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L64-L76"
```

The last row of an affine matrix is always $(0, 0, 1)$, so the result's $w$ is 1 for a point and 0 for a direction, and we don't compute it. `TransformPoint` adds the third column, and `TransformVector` leaves it out.

### The Determinant

The *determinant* of a matrix tells us how much it scales areas [\[14\]](#cite-14):

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L78-L85"
```

For an affine matrix, the last row makes this the same as the determinant of the 2 by 2 part, $ad - bc$. A rotation has a determinant of 1, so it keeps every area the same, and a scale by $(s_x, s_y)$ has $s_x \, s_y$. A matrix that squashes everything onto a line has a determinant of 0.

The sign of the determinant tells us more. It's negative when the matrix mirrors, and a mirror flips the *winding* of every triangle. In part 5, we computed the winding of a triangle from its area, with the same formula as $ad - bc$. A mirror turns a clockwise triangle into a counter-clockwise one, so with back-face culling on, a mirrored sprite disappears [\[15\]](#cite-15). That's why culling is off by default. Press <kbd>F2</kbd> in the demo to turn it on, and the character vanishes whenever it walks to the right, and the coins whenever they show their mirrored side.

### The Inverse

The *inverse* of a matrix undoes it [\[16\]](#cite-16). We'll need it to find the point of the world under the mouse. Its declaration ends the struct:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Mat3.hpp#L87-L99"
```

The defaulted `operator==` compares the arrays, and the `static_assert`s check a few products at compile time. A translation moves a point, but not a direction, and in $T \, S$ the scale happens first.

A general 3 by 3 inverse takes some work, but our matrices are affine, so it's simpler. An affine matrix first does its 2 by 2 part $A$ and then translates by $t$. The inverse undoes these in the opposite order:

$$
p = A^{-1} \, (p' - t) = A^{-1} \, p' - A^{-1} \, t
$$

So the inverse has $A^{-1}$ as its 2 by 2 part, and $-A^{-1} \, t$ as its translation. The inverse of a 2 by 2 matrix is short enough to write down:

$$
\begin{pmatrix} a & b \\ c & d \end{pmatrix}^{-1} = \frac{1}{ad - bc} \begin{pmatrix} d & -b \\ -c & a \end{pmatrix}
$$

That's what `Mat3::Inverse` computes:

```cpp source="2d-software-rasterizer-part-09/rast/src/Mat3.cpp#L17-L36"
```

The division by the determinant is done once, as a multiplication by its reciprocal. A matrix with a determinant of 0 has no inverse, and the result would be infinite. That's the caller's job to avoid, and a camera with a zoom above 0 never has one.

### Vec2

`Vec2` gets three more operators:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Vec2.hpp#L8-L22" ins={9,11-12}
```

The unary minus negates the pivot in $T(-c)$, and `+=` and `-=` move the camera.

The new files are added to the library:

```cmake source="2d-software-rasterizer-part-09/rast/CMakeLists.txt#L1-L20" ins={3,5,10,15}
```

`Mat3.cpp` is the only new source file. The other new files are headers.

## Transform2D

Most objects don't think in matrices. They have a position, a rotation, a scale and a pivot, and turn those into a matrix when they're drawn. That's `Transform2D`, in `rast/include/rast/Transform.hpp`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Transform.hpp#L9-L25"
```

`ToMatrix` is the formula of the pivot, $T(\text{position}) \, R(\theta) \, S(s) \, T(-c)$. Every member has a default, so `Transform2D{}` is the identity, and *designated initializers* can set only the members that matter, like `{ .position = { 100.0f, 50.0f }, .rotation = 0.5f }` [\[17\]](#cite-17).

### Hierarchies

An object's transform doesn't have to be in the world. It can be in the space of another object, its *parent*. A coin that circles around a block has its position in the block's local space, and when the block moves or turns, the coin goes along. To place the child in the world, we transform it into its parent's space, and from there into the world:

$$
M_\text{child to world} = M_\text{parent to world} \; M_\text{child to parent}
$$

A parent can have a parent of its own, and so on. That's a *scene graph* [\[18\]](#cite-18), and every 2D and 3D engine has one.

The gondolas of the Ferris wheel in the demo are children of its hub. Each gondola hangs from a point on the rim of the hub, so it goes around with it. But a gondola should stay level, so it turns back by the hub's rotation. Its matrix is

$$
M_\text{gondola to world} = T(p) \, R(\theta) \, T(-c) \;\; T(r) \, R(-\theta) \, T(-c_g)
$$

and the two rotations cancel each other in the 2 by 2 part, which leaves only a translation. Press <kbd>F1</kbd> in the demo, and the axes of the gondolas keep pointing right and down, while the axes of the hub turn.

## The Camera

The camera decides which part of the world is on the screen. It has a position in the world, the point in the center of the screen, a rotation and a zoom. The camera lives in `rast/include/rast/Camera2D.hpp`:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Camera2D.hpp#L9-L16"
```

The zoom is the number of pixels per world unit. With a zoom of 2, everything looks twice as large, and the screen shows half as much of the world. The viewport size is the size of the surface we draw into, so the camera knows where the center of the screen is.

### The View Matrix

We could describe the camera like any other object, with a `Transform2D`. Its pivot is the center of the screen, which it places at its position in the world, turned by its rotation and scaled by $\frac{1}{\text{zoom}}$, because a camera that zooms in sees a smaller part of the world. That matrix transforms screen space to world space. But to draw, we need the opposite, from world space to screen space. That's the inverse of the camera's transform, and it's called the *view matrix* [\[19\]](#cite-19) [\[20\]](#cite-20).

The inverse of a product is the product of the inverses, in the opposite order. The inverse of $T(p) \, R(\theta) \, S(\frac{1}{z}) \, T(-c)$ is therefore

$$
V = T(c) \; S(z) \; R(-\theta) \; T(-p)
$$

because the inverse of a translation by $t$ is a translation by $-t$, the inverse of a rotation by $\theta$ is a rotation by $-\theta$, and the inverse of a scale by $\frac{1}{z}$ is a scale by $z$. `ViewMatrix` builds it that way, without computing an inverse:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Camera2D.hpp#L18-L25"
```

Read from right to left, the view matrix moves the camera's position to the origin, turns the world the other way, zooms, and moves the origin to the center of the screen. When the camera turns clockwise, the world turns counter-clockwise on the screen. The tests of this part check that `ViewMatrix` is the inverse of the camera's own `Transform2D`, for a million random cameras.

Two small functions use it:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Camera2D.hpp#L27-L31"
```

`WorldToScreen` tells us where a point of the world is on the screen. `ScreenToWorld` goes the other way, with the inverse of the view matrix, so it tells us which point of the world is under the mouse.

## Watertight Tiles

In part 5, the top-left rule made sure that two triangles that share an edge never leave a gap between them, and never draw a pixel twice. But that's only true when the shared corners are *exactly* the same, down to the last bit of the float.

There are two ways to transform the corners of a tile. We can compute the corner in the world, $(x + 18, y)$, and transform it with the view matrix. Or we can make a matrix per tile, $V \, T(x, y)$, and transform the tile's local corner $(18, 0)$ with it. In exact math, both give the same result. With floats, they round differently, and the corner that two tiles share can end up a tiny bit apart. Then the top-left rule can't help anymore, and a pixel can fall between the tiles, or be drawn by both.

The tests of this part drew a ground of 30 by 15 tiles through 2000 random cameras, both ways, and counted every pixel. With a matrix per tile, 26 pixels fell into gaps and 42 were drawn twice. With the world corners transformed by one view matrix, there were no gaps and no pixels drawn twice. That's why the example draws the ground from the world corners of its tiles. For a single sprite, it doesn't matter, because nothing shares its corners.

## Holding Keys and the Mouse Wheel

So far, the examples only asked whether a key was pressed. A camera moves while a key is held down, and zooms with the mouse wheel, so `Window` learns both. The keys come first:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Window.hpp#L21-L41" ins={1-2,6-12,17-20}
```

SDL's key code for a letter is the lowercase character [\[21\]](#cite-21), so `Key::A` is `'a'`. The other keys have bit 30 set, like the F-keys we had.

The window gets two new functions:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Window.hpp#L73-L85" ins={4-9}
```

`WasKeyPressed` is true once, in the frame in which a key goes down. `IsKeyDown` stays true for as long as the key is held. The mouse wheel turns in *notches*, the clicks you feel when you turn it. A smooth wheel or a touchpad can turn by a fraction of a notch.

The window remembers how far the wheel turned:

```cpp source="2d-software-rasterizer-part-09/rast/include/rast/Window.hpp#L111-L114" ins={3-4}
```

Like `m_PressedKeys`, it only holds what happened during the last call to `PollEvents`.

The `static_assert`s in `Window.cpp` check the new key codes:

```cpp source="2d-software-rasterizer-part-09/rast/src/Window.cpp#L16-L31" ins={2-8,13-16}
```

If one of the values were wrong, the library wouldn't compile.

`PollEvents` adds up the turns of the wheel:

```cpp source="2d-software-rasterizer-part-09/rast/src/Window.cpp#L87-L106" ins={4,14-20}
```

A fast turn can send more than one event in a frame, so the notches are added together. With the system's "natural scrolling" on, some mice report the wheel the other way around, and set the event's direction to `SDL_MOUSEWHEEL_FLIPPED` [\[22\]](#cite-22) [\[23\]](#cite-23). Flipping the value back makes a positive value always mean away from the user.

`IsKeyDown` asks SDL for the state of the keyboard:

```cpp source="2d-software-rasterizer-part-09/rast/src/Window.cpp#L235-L241"
```

SDL keeps the state of every key in an array, indexed by *scancode* [\[24\]](#cite-24) [\[25\]](#cite-25). A scancode is the position of a key on the keyboard, while a key code is what the key means in the keyboard's layout. On a French keyboard, the key that types an A is where an English keyboard has its Q. `SDL_GetScancodeFromKey` finds the key that has our key code in the current layout [\[26\]](#cite-26), so `Key::W` is the key that types a W, wherever it is. A key code that no key has gives `SDL_SCANCODE_UNKNOWN`, which is never down.

## The Example

The example shows a world that's larger than the screen, through a camera. It uses the images of part 7, and starts with the same two helpers for the tiles and the characters. Then it draws sprites with a matrix:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L40-L70"
```

`DrawSprite` is part 7's `DrawQuad`, with the corners of the sprite transformed by a matrix. The matrix transforms the sprite's local space to the screen, so it's the view matrix times the sprite's own matrix. The optional `position` moves the sprite's corners in its local space, before the matrix. The ground uses it to transform the world corners of its tiles with the view matrix alone, which keeps them watertight. The texture coordinates come from the rectangle of texels in the sprite sheet.

Lines are drawn between pixels, so a point of the screen becomes the pixel it's in:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L72-L83"
```

`DrawWorldLine` transforms both ends of a line with the view matrix and draws the line between their pixels. A line is one pixel wide at any zoom, because `DrawLine` works in screen space.

The axes of an object show its matrix:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L85-L96"
```

The x-axis is red and the y-axis is green, 12 units long in the object's local space, from its pivot. When the object is turned, its axes turn with it. When it's mirrored, its x-axis points the other way.

The grid of the world covers what the screen shows:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L98-L137"
```

When the camera is turned, the screen shows a turned rectangle of the world. So `DrawGrid` transforms the four corners of the screen to the world, and finds the smallest and the largest x and y among them with `std::ranges::minmax` [\[27\]](#cite-27). The *projection* `&rast::Vec2::x` compares the corners by their x, and a *structured binding* unpacks the result into two corners [\[28\]](#cite-28). The grid covers that rectangle, rounded out to whole tiles. When the camera zooms out very far, the lines would cover the whole screen, so the grid isn't drawn. The red and green lines through the origin are the axes of the world.

### Setting Up

`main` loads the three images:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L153-L164"
```

`Surface::Load` returns a `std::expected`. The loop goes over pointers to the three results, and stops with the first error.

The ground and the camera come next:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L169-L183"
```

The top of the ground is at $y = 0$ in the world, so everything above the ground has a negative y. The camera starts at a point between the block and the Ferris wheel. Its designated initializers leave the rotation at 0 and the zoom at 1. <kbd>R</kbd> copies `startCamera` back into `camera`. The keys are printed to the console, or to the browser's developer console on the web.

### The Keys

The function keys and <kbd>R</kbd> are pressed once:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L188-L212"
```

<kbd>F2</kbd> sets the rasterizer's cull mode of part 5. The time since the last frame, `deltaTime`, makes the camera move at the same speed at any frame rate. It's at most a tenth of a second, so the camera doesn't jump after a pause, like when the browser's tab was hidden.

The camera moves while a key is held down:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L214-L245"
```

The keys give a direction on the screen. When the camera is turned, "up on the screen" is another direction in the world, so the direction is turned by the camera's rotation, with `TransformVector`, because it's a direction and not a point. Dividing by the zoom keeps the speed the same on the screen, 120 pixels per second, at any zoom. <kbd>Q</kbd> and <kbd>E</kbd> turn the camera by one radian per second.

### Zooming Around the Mouse

A zoom around the center of the screen feels wrong when you point at something. The point under the mouse should stay under the mouse:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L247-L256"
```

The mouse's pixel becomes the point in the middle of that pixel. Before the zoom, `before` is the point of the world under the mouse. After the zoom, the same pixel shows another point of the world, `after`. Moving the camera by the difference moves `before` back under the mouse. Every notch zooms by a factor of 1.25, with `std::pow` so that half a notch zooms by $\sqrt{1.25}$ [\[29\]](#cite-29), and the zoom stays between $\frac{1}{4}$ and 8.

### The Character

The character walks back and forth, mirrored with a negative scale:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L258-L273"
```

The walk works like part 7's, from $x = 600$ to $x = 900$ and back. Part 7 flipped the sprite's texture coordinates to make it look to the right. Here, a scale of $-1$ along x mirrors it. The pivot is between its feet, at the bottom of the sprite, so the mirror flips the character around its middle, and the position puts its feet on the ground at $y = 0$. With <kbd>F3</kbd>, the camera follows the character, a little above the ground.

### Drawing

The view matrix is computed once per frame, and the sky is drawn first:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L275-L281"
```

The sky doesn't move with the camera. Its matrix is a scale from the 48 by 144 texels of the background to the 320 by 180 pixels of the screen, without the view matrix, so it's drawn in screen space and covers the whole screen.

The ground is four rows of tiles:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L283-L292"
```

Every tile passes its top-left corner in the world as `position`, with the view matrix as its matrix. Tiles that share a corner transform exactly the same world point with the same matrix, so they're watertight.

The trees and the bushes stand on the ground:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L294-L299"
```

They're one tile high, so their top-left corner is at $y = -18$.

The block turns around its center, and the coins circle around it:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L301-L320"
```

The coins are children of the block. Their positions are on a circle around the block's pivot, in the block's local space, and `blockToWorld * coin.ToMatrix()` carries them into the world. They never compute an angle around the block, but they go around it, because the block turns. Each coin's scale along x follows a cosine, from 1 through 0 to $-1$ and back, so it looks like the coin flips around its vertical axis. Half of the time, its determinant is negative, and with <kbd>F2</kbd>, the coins disappear while they show their mirrored side.

The Ferris wheel is a hub with four gondolas:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L322-L349"
```

The hub is the blue ring from the tile sheet, turning around its center. Its legs are lines in the world. Its spokes are lines in the hub's local space, from its pivot to the rim, so they're drawn with `view * hubToWorld` and turn with the hub. Each gondola hangs from the middle of its top edge at a point on the rim, and turns back by `-hub.rotation`, so it stays level. The gondolas are drawn after the hub, so they're in front of it.

The character is drawn last:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L351-L354"
```

Its matrix comes from the `Transform2D` that we made earlier, and its two frames of animation alternate six times per second.

### The Tile Under the Mouse

The inverse of the view matrix finds the tile under the mouse:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L356-L366"
```

`ScreenToWorld` turns the mouse's position into a point of the world. Rounding it down to a multiple of the tile size gives the top-left corner of the tile, and its four edges are drawn as lines in the world. When the camera turns or zooms, the outline turns and zooms with the tile.

The grid and the axes come last:

```cpp source="2d-software-rasterizer-part-09/examples/part-09-transforms/main.cpp#L368-L385"
```

The grid is white with an alpha of 64, so it's drawn with `AlphaBlend` from part 8. The axes are drawn at the pivot of every object, with the same matrix as the object.

<iframe class="embed embed-rast" src="/demos/2d-software-rasterizer-9-transforms/index.html" title="A platformer world of 320 by 180 pixels, scaled up four times, seen through a camera: a grassy ground with trees, a yellow block that turns with four coins circling around it, a Ferris wheel whose four gondolas stay level, and a character that walks back and forth. A yellow square outlines the tile under the mouse." loading="lazy" allowfullscreen></iframe>

<div class="caption">

The example of part 9. Click the demo first, so that it gets the keys. Move the camera with the arrow keys or <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd>, turn it with <kbd>Q</kbd> and <kbd>E</kbd>, zoom with the mouse wheel, and reset it with <kbd>R</kbd>. <kbd>F1</kbd> shows the grid of the world and the axes of the objects, <kbd>F2</kbd> turns on back-face culling, and <kbd>F3</kbd> makes the camera follow the character.

</div>

Zoom in a little, or turn the camera, and the pixel art gets uneven. Some texels become two pixels wide, and others one, and the edges of turned sprites get jagged. That's nearest-neighbor sampling, which picks one texel per pixel. In part 12, *bilinear filtering* blends the nearest texels, and *supersampling* smooths the edges. For now, a zoom of a whole number, like 2 or 3, keeps pixel art sharp.

## What's Next

We can place, turn, scale and mirror sprites in a world, and look at it through a camera. But every sprite is still a rectangle of texels that we pick by hand from a sprite sheet, and the ground is a loop over tiles. In part 10, we'll make sprites a part of the library, with a `Sprite` that's drawn with a `Transform2D` and its pivot, a `SpriteSheet` that cuts an image into frames, a `SpriteAnimation` that plays them, and a `TileMap` that loads a level from a text file, with a fast path for tiles that aren't turned or scaled. And the camera will follow an animated character through it.

## References

<span id="cite-1"></span>\[1\] Wikipedia, “Rotation matrix”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Rotation_matrix](https://en.wikipedia.org/wiki/Rotation_matrix). \[Accessed: 28- Nov- 2026\].

<span id="cite-2"></span>\[2\] Wikipedia, “Transformation matrix”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Transformation_matrix](https://en.wikipedia.org/wiki/Transformation_matrix). \[Accessed: 28- Nov- 2026\].

<span id="cite-3"></span>\[3\] Wikipedia, “Homogeneous coordinates”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Homogeneous_coordinates](https://en.wikipedia.org/wiki/Homogeneous_coordinates). \[Accessed: 28- Nov- 2026\].

<span id="cite-4"></span>\[4\] J. D. Foley, A. van Dam, S. K. Feiner and J. F. Hughes, Computer Graphics: Principles and Practice, 2nd ed. in C. Reading, MA: Addison-Wesley, 1996.

<span id="cite-5"></span>\[5\] Wikipedia, “Affine transformation”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Affine_transformation](https://en.wikipedia.org/wiki/Affine_transformation). \[Accessed: 28- Nov- 2026\].

<span id="cite-6"></span>\[6\] Wikipedia, “Matrix multiplication”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Matrix_multiplication](https://en.wikipedia.org/wiki/Matrix_multiplication). \[Accessed: 28- Nov- 2026\].

<span id="cite-7"></span>\[7\] Microsoft, “XMMatrixMultiply function”, Microsoft Learn, 2026. \[Online\]. Available: [https://learn.microsoft.com/en-us/windows/win32/api/directxmath/nf-directxmath-xmmatrixmultiply](https://learn.microsoft.com/en-us/windows/win32/api/directxmath/nf-directxmath-xmmatrixmultiply). \[Accessed: 28- Nov- 2026\].

<span id="cite-8"></span>\[8\] G-Truc Creation, “OpenGL Mathematics (GLM)”, github.com, 2026. \[Online\]. Available: [https://github.com/g-truc/glm](https://github.com/g-truc/glm). \[Accessed: 28- Nov- 2026\].

<span id="cite-9"></span>\[9\] M. Park et al., “P2128: Multidimensional subscript operator”, WG21, 2026. \[Online\]. Available: [https://wg21.link/P2128](https://wg21.link/P2128). \[Accessed: 28- Nov- 2026\].

<span id="cite-10"></span>\[10\] cppreference.com, “Operator overloading”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/language/operators](https://en.cppreference.com/w/cpp/language/operators). \[Accessed: 28- Nov- 2026\].

<span id="cite-11"></span>\[11\] cppreference.com, “std::sin”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/numeric/math/sin](https://en.cppreference.com/w/cpp/numeric/math/sin). \[Accessed: 28- Nov- 2026\].

<span id="cite-12"></span>\[12\] cppreference.com, “std::cos”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/numeric/math/cos](https://en.cppreference.com/w/cpp/numeric/math/cos). \[Accessed: 28- Nov- 2026\].

<span id="cite-13"></span>\[13\] cppreference.com, “Friend declaration”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/language/friend](https://en.cppreference.com/w/cpp/language/friend). \[Accessed: 28- Nov- 2026\].

<span id="cite-14"></span>\[14\] Wikipedia, “Determinant”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Determinant](https://en.wikipedia.org/wiki/Determinant). \[Accessed: 28- Nov- 2026\].

<span id="cite-15"></span>\[15\] Wikipedia, “Back-face culling”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Back-face_culling](https://en.wikipedia.org/wiki/Back-face_culling). \[Accessed: 28- Nov- 2026\].

<span id="cite-16"></span>\[16\] Wikipedia, “Invertible matrix”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Invertible_matrix](https://en.wikipedia.org/wiki/Invertible_matrix). \[Accessed: 28- Nov- 2026\].

<span id="cite-17"></span>\[17\] cppreference.com, “Aggregate initialization, Designated initializers”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/language/aggregate_initialization#Designated_initializers](https://en.cppreference.com/w/cpp/language/aggregate_initialization#Designated_initializers). \[Accessed: 28- Nov- 2026\].

<span id="cite-18"></span>\[18\] Wikipedia, “Scene graph”, en.wikipedia.org, 2026. \[Online\]. Available: [https://en.wikipedia.org/wiki/Scene_graph](https://en.wikipedia.org/wiki/Scene_graph). \[Accessed: 28- Nov- 2026\].

<span id="cite-19"></span>\[19\] J. van Oosten, “Understanding the View Matrix”, 3dgep.com, 2018. \[Online\]. Available: [https://www.3dgep.com/understanding-the-view-matrix/](https://www.3dgep.com/understanding-the-view-matrix/). \[Accessed: 28- Nov- 2026\].

<span id="cite-20"></span>\[20\] T. Akenine-Möller, E. Haines, N. Hoffman, A. Pesce, M. Iwanicki and S. Hillaire, Real-Time Rendering, 4th ed. Boca Raton, FL: CRC Press, 2018.

<span id="cite-21"></span>\[21\] SDL, “SDL_Keycode”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_Keycode](https://wiki.libsdl.org/SDL3/SDL_Keycode). \[Accessed: 28- Nov- 2026\].

<span id="cite-22"></span>\[22\] SDL, “SDL_MouseWheelEvent”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_MouseWheelEvent](https://wiki.libsdl.org/SDL3/SDL_MouseWheelEvent). \[Accessed: 28- Nov- 2026\].

<span id="cite-23"></span>\[23\] SDL, “SDL_MouseWheelDirection”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_MouseWheelDirection](https://wiki.libsdl.org/SDL3/SDL_MouseWheelDirection). \[Accessed: 28- Nov- 2026\].

<span id="cite-24"></span>\[24\] SDL, “SDL_GetKeyboardState”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState). \[Accessed: 28- Nov- 2026\].

<span id="cite-25"></span>\[25\] SDL, “SDL_Scancode”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_Scancode](https://wiki.libsdl.org/SDL3/SDL_Scancode). \[Accessed: 28- Nov- 2026\].

<span id="cite-26"></span>\[26\] SDL, “SDL_GetScancodeFromKey”, SDL3 Wiki, 2026. \[Online\]. Available: [https://wiki.libsdl.org/SDL3/SDL_GetScancodeFromKey](https://wiki.libsdl.org/SDL3/SDL_GetScancodeFromKey). \[Accessed: 28- Nov- 2026\].

<span id="cite-27"></span>\[27\] cppreference.com, “std::ranges::minmax”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/algorithm/ranges/minmax](https://en.cppreference.com/w/cpp/algorithm/ranges/minmax). \[Accessed: 28- Nov- 2026\].

<span id="cite-28"></span>\[28\] cppreference.com, “Structured binding declaration”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/language/structured_binding](https://en.cppreference.com/w/cpp/language/structured_binding). \[Accessed: 28- Nov- 2026\].

<span id="cite-29"></span>\[29\] cppreference.com, “std::pow”, cppreference.com, 2026. \[Online\]. Available: [https://en.cppreference.com/w/cpp/numeric/math/pow](https://en.cppreference.com/w/cpp/numeric/math/pow). \[Accessed: 28- Nov- 2026\].
