---
title: "C++ Fast Track for Games Programming Part 18: Platformer"
description: "Platformer: build a complete 2D side-scrolling platformer from a fresh template, with scenes, tile levels, a camera, jumping that feels good, enemies, sound, menus and settings."
slug: cpp-fast-track-18-platformer
lastUpdated: 2026-11-23
---

<img src="/images/cpp-logo.png" alt="C++ Fast Track" width="150" class="thumb" />

In the previous parts, you learned the pieces of a game one at a time, like sprites, tiles, classes, files, physics, AI and sound. In this part, you put them together, and build a complete game from a fresh copy of the template. It's a 2D side-scrolling platformer called *Alien Jump*. You will:

1. split the game into *scenes*, like a title screen and the game itself,
2. load levels from text files, and draw them with a tile map,
3. follow the player with a camera,
4. make an alien character that runs, falls, jumps, and collides with the level,
5. tweak the jump until it feels good,
6. add coins, spikes, lives and a flag at the end of each level,
7. add enemies that walk and fly,
8. add sound effects and music,
9. and add a main menu, a pause menu, a level picker and a settings screen.

This part doesn't continue the code of an earlier part. Everything the game needs is explained here, so you only need to know the basics of C++ and classes. It's a long journey, but every section ends with a game that runs, so you can take a break after completing one of the sections and continue later where you left off.

This is what you will build in this tutorial:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-settings/index.html" title="Alien Jump: a platformer with a main menu, three levels with coins, spikes and enemies, sound and music" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Alien Jump. Click the demo first, so that it gets the keys and can play sound. Run with the arrows or <kbd>A</kbd> and <kbd>D</kbd>, jump with <kbd>Space</kbd>, and pause with <kbd>P</kbd>.

</div>

## Getting Started

As usual, we start with a fresh copy of the template. Download it here:

[<img src="/images/github-mark.svg" alt="GitHub" width="120" class="thumb light-only" /><img src="/images/github-mark-white.svg" alt="GitHub" width="120" class="thumb dark-only" />https://github.com/3dgep/tmpl8](https://github.com/3dgep/tmpl8)

[<img src="/images/zip1.png" alt="Download tmpl8 as a zip file" width="120" class="thumb" />tmpl8-main.zip](https://github.com/3dgep/tmpl8/archive/refs/heads/main.zip)

Extract the zip file to `C:\Projects\C++ Fast Track`, and rename the `tmpl8-main` folder to `Part 18`.

The game also needs images, levels, sounds and music. Download them here:

[<img src="/images/zip1.png" alt="Download the assets of part 18 as a zip file" width="120" class="thumb" />part-18-assets.zip](/downloads/part-18-assets.zip)

Extract this zip file to the `Part 18` folder. Its `assets` will be added to the `assets` folder of the template:

```txt
assets
├── backgrounds   the scrolling background of each level, and of the menus
├── levels        level1.txt, level2.txt and level3.txt
├── music         the music of the menus and the levels
├── sounds        the sound effects
├── ui            the title, the buttons and the panel of the menus
├── characters.png
├── font.png
├── tiles.png
└── CREDITS.md
```

:::note
We will only be using the assets that come from the assets zip file above. Feel free to delete the unused assets that come from the original template.
:::

The images come from [Pixel Platformer](https://kenney.nl/assets/pixel-platformer), [UI Pack (Adventure)](https://kenney.nl/assets/ui-pack-adventure), [UI Pack (Pixel Adventure)](https://kenney.nl/assets/ui-pack-pixel-adventure) and [Kenney Fonts](https://kenney.nl/assets/kenney-fonts) by Kenney. The sound effects come from Kenney's [Digital Audio](https://kenney.nl/assets/digital-audio), [Interface Sounds](https://kenney.nl/assets/interface-sounds) and [Music Jingles](https://kenney.nl/assets/music-jingles), from [512 Sound Effects (8-bit style)](https://opengameart.org/content/512-sound-effects-8-bit-style) by Juhani Junkala, [Victory](https://opengameart.org/content/victory) by celestialghost8 and the [Chiptune SFX Pack](https://opengameart.org/content/chiptune-sfx-pack) by FrogPog. The music is from [4 Chiptunes (Adventure)](https://opengameart.org/content/4-chiptunes-adventure) by Juhani Junkala. They all share their work for free, under the [CC0](https://creativecommons.org/publicdomain/zero/1.0/) license. `CREDITS.md` lists which file came from where.

Open `tmpl8.slnx` in the `Part 18` folder in Visual Studio.

### A Smaller Screen

The template draws on a screen of 800×512 pixels. That's a lot of pixels for pixel art. The tiles of this game are only 18×18 pixels, and the characters 24×24, so they would look tiny on an 800×512 screen. So let's first make a change to the template. Let's first make the screen smaller so it fits better with the assets we're using. We'll set the screen size to 480×270 pixels, and make the window twice as large as the screen using a screen scale factor of 2, so that the pixels look larger. The pixels won't get blurry when the window is scaled up, because the template uses SDL's `SDL_SCALEMODE_PIXELART` to scale screen to the size of the window (more on that later).

The size of the screen is set in the template. Open `template.hpp` in the `template code` folder of the **Solution Explorer** (on disk, it's in `src/Tmpl8`), and change the size near the top of the file:

```cpp source="tmpl8-part-18/start/src/Tmpl8/template.hpp#L10-L18" {1-5,7}
```

`ScreenScale` is new. We'll use it to tell the template how much larger the window is than the screen. Open `template.cpp`, and find the `ScaleWindow` function. It calculates the size of the window, so multiply the size of the screen by `ScreenScale` there:

```cpp source="tmpl8-part-18/start/src/Tmpl8/template.cpp#L144-L148" {4}
```

Now the window is twice as wide and twice as high as the screen.

Then find `SDL_CreateWindowAndRenderer` in `SDL_AppInit`, and make the window `ScreenScale` times as large as the screen there too:

```cpp source="tmpl8-part-18/start/src/Tmpl8/template.cpp#L201-L201"
```

You don't have to change anything else, because the template already stretches the screen to fill the window. You can see how a few lines further down in `SDL_AppInit`:

```cpp source="tmpl8-part-18/start/src/Tmpl8/template.cpp#L212-L215"
```

`SDL_SetRenderLogicalPresentation` tells SDL that the game draws on a screen of `ScreenWidth`×`ScreenHeight` pixels, whatever the size of the window. SDL scales that screen up to fill the window, and adds black bars at the sides if the window has a different shape (that's what `LETTERBOX` means). Every frame, the template copies the screen into the `frameBuffer` texture, and SDL draws that texture over the window. `SDL_SetTextureScaleMode` tells SDL how to scale the texture. By default, SDL mixes the colours of neighbouring pixels when it scales a texture up, and that makes pixel art look blurry. With `SDL_SCALEMODE_PIXELART`, every pixel stays a sharp square, even when the window isn't an exact multiple of the screen, like in fullscreen on most monitors.

The window is now twice as wide and twice as high as the screen, so every pixel of the screen becomes a sharp block of 2×2 pixels in the window. Press <kbd>F5</kbd>, and you see that the spinning gun turret and the text of the template are twice as large now. Try making the game fullscreen with the <kbd>F11</kbd> (or <kbd>Alt</kbd>+<kbd>Enter</kbd>) shortcuts. The text and the spinning turret should stay sharp (well, maybe the spinning turret gets blurry because its spinning so fast, depending on the frame-rate).

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-template/index.html" title="The template's spinning gun turret, on a screen of 480×270 pixels that is shown twice as large" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The template on a screen of 480×270 pixels, shown twice as large. Every pixel is a sharp block of 2×2 pixels.

</div>

### Adding Files

This game will have more code than the earlier parts, but this time, we're not going to clutter up `game.cpp` with global variables like we did in the previous parts. Every class gets its own header file (`.hpp`) and source file (`.cpp`). There's going to be a lot of files, and they all go into the `src` folder (short for *source*) of the `Part 18` folder, next to `game.cpp` and `game.hpp`. The template's own files are in `src/Tmpl8`, a folder named after the template's namespace.

To add a file to the project, right-click the `tmpl8` project in the **Solution Explorer**, and select **Add** > **New Item...**. Choose **C++ File (.cpp)** for a source file, or **Header File (.h)** for a header file, and type the name with the `src` folder in front of it, like `src\scene.hpp`. Visual Studio puts new files in the folder of the project file (`tmpl8.vcxproj`), which is the `Part 18` folder, so without `src\` the file would end up next to `tmpl8.slnx`. You can also click **Browse...** next to the **Location**, and select the `src` folder.

:::tip
If you change the **Location**, Visual Studio remembers it, so you only have to change it for your first file.
:::

:::note
When adding a new item to a Visual Studio Project, you may either see the **Add New Item** dialog box:

<img src="/images/cpp-fast-track-18/01-add-new-item.png" alt="The Add New Item dialog box of the tmpl8 project, with Header File (.h) selected. Below the list are the Name field (scene.hpp), the Location field (C:\Projects\C++ Fast Track\Part 18\src\) with a Browse... button next to it, and the Show Compact View button." width="1415" height="981" class="screenshot" />

<div class="caption">

The **Add New Item** dialog box, with the **Location** and the **Browse...** button below the list of item templates.

</div>

or you might see the compact view, which has no **Location**:

<img src="/images/cpp-fast-track-18/02-add-new-item-compact.png" alt="The compact Add new item dialog box, with Part 18\ in front of the name field, which says src\scene.hpp. Below it are a Show all templates link and the Add and Cancel buttons." width="661" height="221" class="screenshot" />

<div class="caption">

The compact view of the **Add new item** dialog box, with `src\` in front of the name of the new file.

</div>

In both, typing `src\` in front of the name puts the file in the `src` folder. Press the **Show Compact View** button in the **Add New Item** dialog box to switch to the compact view, or press the **Show all templates** link in the compact view to switch back.

The compact view may show this error when adding files to a subfolder:

<img src="/images/cpp-fast-track-18/03-add-new-item-error.png" alt="A Microsoft Visual Studio message box for Add new item that says: Failed to create file 'src\scene.hpp': The method or operation is not implemented." width="651" height="293" class="screenshot" />

<div class="caption">

The error of the compact view, after typing `src\scene.hpp` as the name.

</div>

Despite the message, Visual Studio did create the file in the `src` folder. It just didn't add it to the project. Right-click the `tmpl8` project in the **Solution Explorer**, select **Add** > **Existing Item...**, and select the new file in the `src` folder to add it.
:::

A file in the `src` folder can include another file in the `src` folder by its name, using double quotes like this: `#include "scene.hpp"`. With double quotes, the compiler first looks for the included file in the folder of the file that includes it. The template's headers, like `surface.hpp`, are in `src/Tmpl8`. The compiler finds them too, because the project has that folder in its **Additional Include Directories**.

The `CMakeLists.txt` file and the `build-web.bat` script, which builds your game for the web, already include every `.cpp` file in the `src` folder and its subfolders.

## Scenes

Our game will have multiple scenes. A title screen with a main menu, a settings screen, a level scene, and a game over screen. Each scene draws something different, and reacts to the keys in a different way. If everything was in `Game::Tick`, it would be one huge function full of `if` statements that check which screen is showing.

Instead, each screen is a *scene*, an object of its own class, with its own `Tick` and `Draw` methods. The game shows one scene at a time, and a scene can tell the game to switch to another scene.

### The Scene Class

Add a new header file `scene.hpp`:

```cpp source="tmpl8-part-18/1-scenes/src/scene.hpp#L1-L15"
```

The `Scene` is a *base class*. It says which functions every scene has, but it doesn't do anything itself. The `virtual` in front of `Tick` and `Draw` means that a class that *derives* from `Scene` can give the function its own code, and that the game calls that code for the correct method, even when it only knows that the object is a `Scene`. The `= 0` at the end, makes them *pure virtual* functions. The `Scene` is an *abstract class* and can't be instantiated directly. You need to create a concrete class that derives from `Scene` and implements the pure-virtual functions before you can create a `Scene` object.

The *destructor* `~Scene` is virtual too. When the game deletes a scene, through a pointer to `Scene`, the virtual destructor makes sure that the destructor of the real class runs (and with it, the destructors of its members).

`class Surface;` on line 5 is a *forward declaration*. It tells the compiler that `Surface` is a class, without needing to include `surface.hpp`. That's enough for a function that only takes a reference or a pointer to a `Surface`, but if we want to actually use an object of type `Surface`, then we need to include `surface.hpp`. [Forward declarations and definitions](https://www.learncpp.com/cpp-tutorial/forward-declarations/) on Learn C++ explains the idea with functions, and the [forward declaration](https://en.cppreference.com/cpp/language/class#Forward_declaration) of a class is described on cppreference.com.

### Text

The scenes show text on the screen, like "PRESS ENTER TO PLAY". The template's `Surface::Print` method uses a tiny font, which is fine for debugging, but would be hard to read for someone playing the game. The assets contain a pixel font that matches the art used in our game. `font.png` is a sprite sheet with a frame for every character from the space to the `~`, in the order of their [ASCII](https://en.cppreference.com/cpp/language/ascii) codes (16 characters on a row, and 6 rows).

<img src="/images/cpp-fast-track-18/font.png" alt="The pixel font of font.png, enlarged, in a grid of 6 rows of 16 frames with the frame index under each character, from 0 at the top left to 95 at the bottom right. Frame 0 is the space, 16 to 25 are the digits 0 to 9, 33 to 58 are the uppercase letters A to Z, and 65 to 90 repeat the uppercase letters where the lowercase letters would be. Frame 94 is the tilde." width="737" height="449" class="screenshot pixelated" />

<div class="caption">

The frames of `font.png`, shown five times as large, with the frame index under each character. Every character is 8 pixels wide and 9 pixels high. The font has no lowercase letters, so their frames show the uppercase letters again.

</div>

Add a header file `text.hpp` for a class that prints with it:

```cpp source="tmpl8-part-18/1-scenes/src/text.hpp#L1-L23"
```

`Print` draws `text` on the `screen`, with the top-left corner of the first character at `x` and `y`. `Centre` draws it in the middle of the screen, so it only needs the `y` coordinate of the text in the screen. The `font` member variable is a sprite of `font.png`, with 16 columns and 6 rows of characters. Every character in `font.png` is equally wide (the font is *monospace*), so the `Width` method multiplies the number of characters by the distance from one character to the next. This works for single-line strings. You will need to modify this function if you want to use it with multi-line strings.

Both the `Print` and `Center` functions take an [`std::string_view`](https://en.cppreference.com/cpp/string/basic_string_view) argument for the text to print on the screen. An `std::string_view` is a *view* of a string that just stores a pointer to the first character in the string and the length of the string. An `std::string_view` can be constructed from a string literal like `"Hello, World"` or from an `std::string`. Since it just stores a pointer to the text, it doesn't need to copy anything so it's very cheap to construct an `string_view`. A `string_view` is a *view* (it's view-only, or read-only). It can't be used to modify the original string, so you should prefer to pass strings to functions using an `std::string_view` (by value) instead of using `const char*` or `const std::string&`.

The `Advance` and `Height` members are `static constexpr`. `static` means that they belong to the class instead of to each object (`Text::Height` doesn't need a `Text`), and `constexpr` that their value is known at compile time.

Add a source file `text.cpp`, with `Print`:

```cpp source="tmpl8-part-18/1-scenes/src/text.cpp#L1-L16"
```

`Print` draws characters one by one, from left to right. The frame of a character is its code minus the code of the space, because frame 0 is the space. A space (or any character not in `font.png`) has nothing to draw, so it's just skipped, but it still moves `x` forward to the next character.

The `Centre` method centers the text on screen:

```cpp source="tmpl8-part-18/1-scenes/src/text.cpp#L18-L22"
```

`Centre` uses the `Print` method to print the text in the middle of the screen, which is handy for titles and menus. The middle of the screen is at half the screen width ($s_w/2$). The x-coordinate is shifted to the left by half of the width of the text ($w/2$) using the following formula:

$$
x = \frac{s_w}{2} - \frac{w}{2}
$$

which is equivalent to:

$$
x = \frac{s_w - w}{2}
$$

### The Game Switches Scenes

The game owns the scene that is currently being shown on the screen, and a scene can ask for it to switch to another scene. Open `game.hpp`, and include the new headers at the top:

```cpp source="tmpl8-part-18/1-scenes/src/game.hpp#L1-L10" {5-6,10}
```

`scene.hpp` and `text.hpp` are the headers that you just wrote. They're in the same folder as `game.hpp`, so their names are enough. `<memory>` is a header in the Standard Template Library (STL). It includes `std::unique_ptr` which we'll use to store a pointer to the current scene, and the next scene.

At the bottom of the class, remove the example of the template, the `rotatingGun` sprite and `frame`. Then add these members:

```cpp source="tmpl8-part-18/1-scenes/src/game.hpp#L45-L54" {1-3,8-10}
```

A scene is pointer to a class that is derived from `Scene`. The game doesn't need to know about the different scenes it needs to show. Instead, we only need to give the `Game` class a pointer to a `Scene` and the concrete scene classes will implement the `Tick` and `Draw` functions to update and render the scene. An `std::unique_ptr` is a pointer that takes unique *ownershop* of the object that it points to. When the `unique_ptr` is destroyed, or another object is assigned to it, it deletes the object it currently points to. You never have to call `delete` yourself, and the object can never be forgotten nor can the memory "leak".

The Game stores two pointers: one for the current scene and one for the next scene. A scene calls `ChangeScene` while its own `Tick` runs. If `ChangeScene` replaced the scene right away, the `unique_ptr` would delete the scene whose `Tick` is still running, and the program would crash. So `ChangeScene` only remembers the next scene, and the game switches to that scene at the end of the `Game::Tick` function. Since an `std::unique_ptr` can't be copied (if it could be, it wouldn't be very unique now would it?), we'll use the `std::move` utility function to *move* the `next` pointer into `nextScene` pointer in the `ChangeScene` method (line 46).

The game also owns a `Text` object, so that all the scenes can use the same `font.png` file. The `GetText` method can be used by the scene to get a reference to the game's `Text` object.

Now open `game.cpp` and replace it with this:

```cpp source="tmpl8-part-18/1-scenes/src/game.cpp#L1-L22" {3,5,14}
```

:::caution
We haven't made the `MenuScene` class yet, so this won't compile yet. We'll make the first scene class in the next section.
:::

The `std::make_unique<MenuScene>(*this)` function makes a `MenuScene` object, and assigns it to the `scene` variable. The menu scene needs a reference to the game (for the keys, and text and to switch scenes using the game's `ChangeScene` method). `this` is a special pointer to the instance of the class that the function is invoked on (in this case, a pointer the the `Game` instance), so `*this` dereferences the pointer to the game and passes it as a reference to the `MenuScenes` constructor.

:::note
You could also write `scene = std::unique_ptr<MenuScene>(new MenuScene(*this));`, which does the same thing as [`std::make_unique`](https://en.cppreference.com/cpp/memory/unique_ptr/make_unique). `std::make_unique` is shorter, and it keeps `new` out of your code. Every `new` needs a matching `delete`. A `unique_ptr` deletes the object for you so you don't need to use `delete` to delete the object that a `unique_ptr` points to, and with `std::make_unique`, the object is in a `unique_ptr` from the moment it exists. So there's never a moment where you could forget to delete it. The rule of thumb in modern C++ is to avoid using `new` or `delete` directly, and to use `std::make_unique` (or `std::make_shared` for a `std::shared_ptr`) instead. The [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) say the same in rules [R.11](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#rr-newdelete) ("Avoid calling `new` and `delete` explicitly") and [R.23](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#rr-make_unique) ("Use `make_unique()` to make `unique_ptr`s").
:::

The game's `Tick` function just `Tick`s and `Draw`s the scene:

```cpp source="tmpl8-part-18/1-scenes/src/game.cpp#L24-L38" {6-13}
```

The template gives `Game::Tick` the time since the previous frame in milliseconds. The scenes work in seconds, which makes speeds like "120 pixels per second" easy to read and reason about. But when a frame takes very long time (for example, when you're debugging, or the window was dragged around), everything would jump a long way in one frame, and the player could fall right out of the world. `std::min` makes sure that a frame never has a time delta of more than 1/30 of a second. It's better to let the game run slower than to let the physics explode with a huge delta time value! The [Game Loop](https://gameprogrammingpatterns.com/game-loop.html) chapter of *Game Programming Patterns* by Robert Nystrom explains the different ways a game can deal with the time between frames, and Glenn Fiedler's [Fix Your Timestep!](https://gafferongames.com/post/fix_your_timestep/) goes deeper into fixed time steps for physics.

After the scene is `Tick`ed, it gets `Draw`n. If the current scene requested a scene change, the next scene takes over. `scene = std::move(nextScene)` deletes the current scene, and leaves `nextScene` empty (a `nullptr`) again.

### The Menu Screen and the Play Scene

The first scene is the menu scene. Add a header file `menu_scene.hpp` (it becomes the main menu later):

```cpp source="tmpl8-part-18/1-scenes/src/menu_scene.hpp#L1-L22"
```

`MenuScene` is publicly derived from the `Scene` base class (that's the `: public Scene`), and it implements the virtual `Tick` and `Draw` methods from `Scene`. The `override` specifier tells the compiler that these functions replaces the virtual functions of the `Scene` class. If you mistype the function name or the function signature doesn't match, then the compiler will give you an error if the base class doesn't have a matching virtual function. Without the `override` specifier, the compiler will quietly add a new function to your class that doesn't match a function in the derived class.

The scene keeps a reference to the game. `class Game;` (on line 8) is a forward declaration again. A reference doesn't need more than that, so `menu_scene.hpp` doesn't have to include `game.hpp`. The `Game` class will only be used in `menu_scene.cpp`, so it will be included there.

Add the source file `menu_scene.cpp`, with `Tick`:

```cpp source="tmpl8-part-18/1-scenes/src/menu_scene.cpp#L1-L12"
```

:::caution
We haven't made the `PlayScene` class, so this won't compile yet. We'll make the `PlayScene` class in the next section.
:::

When the player presses <kbd>Enter</kbd>, the game switches to `PlayScene`. Since `GetKeyPressed` is only true in the frame in which the key is pressed, holding <kbd>Enter</kbd> doesn't keep switching scenes every frame.

Below `MenuScene::Tick`, add the `MenuScene::Draw` method:

```cpp source="tmpl8-part-18/1-scenes/src/menu_scene.cpp#L14-L20"
```

`0xdff6f5` is a light blue sky color, and `title.png` is the name of the game on a banner, drawn in the middle of the screen. Below it, the font of the game says what to do.

<img src="/images/cpp-fast-track-18/title.png" alt="The title banner of the game: a red ribbon with a light border and folded ends, with ALIEN JUMP in white pixel letters with a dark outline." width="512" height="128" class="screenshot pixelated" />

<div class="caption">

`title.png`, shown in the `MenuScene`.

</div>

The play scene doesn't do much yet. Add `play_scene.hpp`:

```cpp source="tmpl8-part-18/1-scenes/src/play_scene.hpp#L1-L20"
```

It looks just like `MenuScene`, without the title. Add `play_scene.cpp`, with `Tick`:

```cpp source="tmpl8-part-18/1-scenes/src/play_scene.cpp#L1-L13"
```

For now, <kbd>Enter</kbd> goes back to the title screen, so that you can see that the switch works both ways. 

Add the `PlayScene::Draw` method:

```cpp source="tmpl8-part-18/1-scenes/src/play_scene.cpp#L15-L21"
```

It just clears the screen to the same sky color and prints some text to the screen using the game's `Text` object. Press <kbd>F5</kbd> to debug the game in Visual Studio, and press <kbd>Enter</kbd> a few times to switch between scenes:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-scenes/index.html" title="The title screen of Alien Jump; Enter switches to the play scene and back" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The title screen and the play scene. <kbd>Enter</kbd> switches between them. (Click in the demo first, so that it gets keyboard focus.)

</div>

## The Level

A level is a grid of tiles, like the maps in [part 11](/cpp-fast-track-11-tiles/). This time, the levels are text files, with one character for every tile. Open `assets/levels/level1.txt` in Visual Studio (or in Notepad). Here are the bottom rows of its first 48 columns (the rows above them are empty):

```txt
                  C C                     W
                  BBBB     C C E          C    #
                         ########
  P   g         t      E ########            m
###########   ######################^^###   ####
###########   ###########################   ####
###########   ###########################   ####
```

You can almost see the level in it. Every character is a tile of 18×18 pixels:

| Character | Tile |
| --- | --- |
| `#`, `~`, `*` | ground with grass, sand or snow on top |
| `B` | a crate |
| `C` | a coin |
| `^` | spikes |
| `F` and `\|` | the flag at the end of the level, and its pole |
| `g`, `t`, `c`, `m`, `s` | grass, a tree, a cactus, a mushroom and a snowman (which are only used for decorations) |
| `P` | where the player starts |
| `E` and `W` | where an enemy starts, one that walks and one that flies |
| a space | nothing |

A text file is easy to make and to change. You can design a new level in any text editor, without an special tools. We just need a way to load the level files into our game.

### The Level Class

Add a header file `level.hpp`:

```cpp source="tmpl8-part-18/2-level/src/level.hpp#L1-L31"
```

The level stores its rows of text in a `std::vector` of `std::string`s, so `rows[y][x]` is the character of the tile in column `x` of row `y` in the level text file. `tiles.png` is a sprite sheet of 20×9 tiles, and each one is a frame of the `tiles` sprite.

<img src="/images/cpp-fast-track-18/tiles.png" alt="The 20 by 9 tiles of tiles.png, enlarged, with the row and column numbers. The tiles that the level uses are labelled with their character, and the others are dimmed. The first four columns are the ground: grass tiles labelled # in rows 0 and 1, sand labelled ~ in rows 2 and 3, snow labelled * in rows 4 and 5, and dirt labelled #~* in rows 6 and 7. The crate B is in row 1, column 6, the spikes ^ in row 3, column 8, the two frames of the flag F in row 5, columns 11 and 12, the pole | in row 6, column 11, grass g, a tree t, a cactus c and a mushroom m in row 6, columns 4, 6, 7 and 8, the snowman s in row 7, column 5, and the two frames of the coin C in row 7, columns 11 and 12." width="749" height="371" class="screenshot pixelated" />

<div class="caption">

The tiles of `tiles.png`, (enlarged), with the corresponding character of the level that uses them. The frame of a tile is its row × 20 + its column. The flag and the coin have two animation frames each, and the dirt in rows 6 and 7 are used below all three kinds of ground. `P` (player), `E` (walking enemy) and `W` (flying enemy) aren't tiles in `tiles.png`. They are drawn from `characters.png`.

</div>

Add a source file `level.cpp`, with `Level::Load` first:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L1-L24"
```

An `std::ifstream` reads a file. `std::getline` reads one line of it into the `line` string, and returns `false` when there are no more lines to read, which ends the `while` loop. If the file can't be opened (for example, the file was not found), `NotifyUser` is used to display an error message to the user and exits the application.

The rows in the file don't all have the same length (for example, the level 1 has 5 empty rows of "sky"). So while `Load` reads the rows, it keeps the length of the longest row so far in `columns`. After the last row, `columns` is the length of the longest one, and a second loop makes every row that long. `resize` adds spaces at the end of a shorter row.

Below `Level::Load`, add `Level::TileAt`:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L26-L31"
```

`Level::TileAt` method gives the character of a tile, or a space for a tile outside the level. Other methods of the `Level` class that you'll write later look at the neighbours of a tile, for example to pick the ground tile that fits with the tiles around it, or to check whether a tile next to the player is solid. For a tile at the edge of the level, a neighbour can be outside the level. Because `TileAt` treats every tile outside the level as empty, those methods never have to check the edges of the level themselves.

### Drawing the Tiles

`Level::Frame` tells which frame of `tiles.png` belongs to a tile. Below `Level::TileAt`, add `Level::Frame`:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L33-L51"
```

A `switch` compares the character returned from `TileAt` with a list of `case` statements, and jumps to the one that matches. Several `case` statements can share the same code, like the three kinds of ground on the first line. Most characters always get the same frame, like the crate, which is frame 26 (the 7th tile of the 2nd row). Any other character, like a space, ends up at `default`, and gets no frame. Ground is different, because its frame depends on the tiles around it. We'll use the `GroundFrame` method (defined later) to determine the correct tile to return.

Below `Level::Frame`, add `Level::Draw`, which draws every tile of the level at its place on the screen:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L53-L66"
```

The first loop goes through the rows of the level (`y`). The second loop goes through the columns of each row (`x`). A tile in column `x` and row `y` is drawn at `x * TileSize` and `y * TileSize`. It asks the `Frame` function for the frame of `tiles.png` that belongs to the tile. An empty tile has no frame (`-1`), and `continue` skips drawing it and continues to the next tile.

### Ground That Fits Together

Look at the ground in the screenshot below. The top of a piece of ground has grass on it, and the dirt below it doesn't. A piece of ground also has an edge on the left and the right side, but not between two tiles of ground next to each other. So the frame of a ground tile depends on its *neighbours*. This is called *autotiling*. You only write `#` in the level file, and the game picks the right frame. [How to Use Tile Bitmasking to Auto-Tile Your Level Layouts](https://code.tutsplus.com/how-to-use-tile-bitmasking-to-auto-tile-your-level-layouts--cms-25673t) on Envato Tuts+ shows how to take this further, with all eight neighbours of a tile.

These are the ground tiles in `tiles.png`, in the first four columns of the first eight rows:

<img src="/images/cpp-fast-track-18/ground-tiles.png" alt="The ground tiles of tiles.png, enlarged: four columns and eight rows. Rows 0 to 5 have grass, sand or snow on top, rows 6 and 7 are dirt. Column 0 has an edge on both sides, column 1 on the left, column 2 on neither side, and column 3 on the right." width="692" height="674" class="screenshot pixelated" />

<div class="caption">

The ground tiles of `tiles.png`. The column says which sides have an edge, and the row says what is on top.

</div>

Below `Level::Draw`, add the `Level::IsGround` method, which returns `true` if the tile at `x`, `y` is one of the ground tiles:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L68-L75"
```

`Level::IsGround` treats the tiles outside the level to the left or right and below as ground. That way, the ground below or at the sides of the level don't get a tile with an edge in it, but instead, it looks like the ground continues past the edge of the level.

Below `Level::IsGround`, add the `Level::GroundFrame` method:

```cpp source="tmpl8-part-18/2-level/src/level.cpp#L77-L90"
```

The ground tile to pick depends on the left and the right neighbours. A tile with ground on neither side gets both edges (column 0), and a tile with ground on both sides gets no edges (column 2). The `?:` is the *conditional operator*. `a ? b : c` is `b` when `a` is true, and `c` when it's false. It's a short way to write an `if` and an `else` that each give a value. [The conditional operator](https://www.learncpp.com/cpp-tutorial/the-conditional-operator/) on Learn C++ explains it with more examples, and the [conditional operator](https://en.cppreference.com/cpp/language/operator_other#Conditional_operator) on cppreference has the details.

The *row* depends on the tile above and below it. A tile without ground above it is the top of the ground, so it gets grass, sand or snow. It gets row 0, 2 or 4 when there's no ground below it either (like a floating platform), or row 1, 3 or 5 when there is more ground below it. A tile with ground above it is dirt. It gets row 6, or row 7 (with an edge at the bottom) when there's no ground below it.

There are 20 frames on a row of `tiles.png`, so the frame index in the sprite is `row * 20 + column`.

### Showing the Level

The `PlayScene` loads the first level, and draws it. In `play_scene.hpp`, include `level.hpp`, add a `Level` member variable, and we'll move the constructor to the `play_scene.cpp` file. Change the `play_scene.hpp` file to this:

```cpp source="tmpl8-part-18/2-level/src/play_scene.hpp#L1-L22" {3,14,20}
```

The scene owns its level, so the level becomes a member variable of the `PlayScene` class, and it's destroyed with the scene (for example, when switching back to the main menu).

In `play_scene.cpp`, the constructor loads the level, and `Draw` draws it on the sky. Remove the code in `Tick` and the `#include "menu_scene.hpp"`, because the play scene doesn't go back to the title screen anymore:

```cpp source="tmpl8-part-18/2-level/src/play_scene.cpp#L1-L22" {7-10,14,20}
```

Press <kbd>F5</kbd>, and <kbd>Enter</kbd> on the title screen:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-level/index.html" title="The title screen of Alien Jump; Enter switches to the play scene, which shows the first part of level 1" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The first part of level 1, after <kbd>Enter</kbd> on the title screen. The rest of the level is offscreen to the right. (Click in the demo first, so that it gets keyboard focus.)

</div>

Only the left part of the level fits on the screen. The rest of it is drawn too, but outside the screen, where the sprites are clipped. To see the rest, we'll need a moving camera.

## Camera and Background

A *camera* decides which part of the level to show on the screen. It has a `position`, which is the point of the level that is shown in the top-left corner of the screen. Everything in the level is drawn at its position in the level minus the position of the camera. Moving the camera to the right is the same as drawing the whole level the same distance to the left.

### The Camera Class

Add `camera.hpp` to the `src` folder. The camera is small, so all of its code is in this header:

```cpp source="tmpl8-part-18/3-camera/src/camera.hpp#L1-L34"
```

The camera follows a *target*, like the player. `Goal` is where the camera should be to have the target in the middle of the screen. But it shouldn't show what's past the edges of the level, so `std::clamp` keeps the goal between 0 and the size of the level minus the size of the screen. In a level that's as high as the screen, that means that the camera can't move up or down at all.

`Follow` doesn't jump to the goal, but moves a part of the way there in every frame. With `Speed` 8, it moves 8 × `deltaTime` of the distance, which is 8/60 (about 13%) of the distance in a frame at 60 frames per second. When the target is far away, the camera moves fast, and it slows down when it gets close. That makes the camera move smoothly, instead of jerking along with every step of the player. `MoveTo` does jump to the goal right away, which is what you want at the start of a level.

The camera's position is stored in floating-point for smooth motion, but the `X` and `Y` member functions give the position's integral values, since tiles and entities in the level have to been draw at exact pixel coordinates.

### Drawing Through the Camera

In `level.hpp`, add a forward declaration of `Camera`, and give `Draw` a reference to the camera. The scene also needs to know how large the level is, in pixels:

```cpp source="tmpl8-part-18/3-camera/src/level.hpp#L9-L38" {3,10,13,17-19}
```

`ToTile` turns a position in pixels into the number of the tile at that position. `std::floor` rounds down, also for negative positions (`-0.5` becomes `-1`, the tile to the left of the level, while a cast to `int` would make it `0`).

In `level.cpp`, include `camera.hpp` at the top:

```cpp source="tmpl8-part-18/3-camera/src/level.cpp#L1-L6" {3}
```

The forward declaration of the `Camera` class in `level.hpp` is enough for a pointer or a reference being passed to a function, but `Level::Draw` needs to *use* the camera class, so the `level.cpp` needs to see the whole `Camera` class by including its header file. Now change `Level::Draw` to this:

```cpp source="tmpl8-part-18/3-camera/src/level.cpp#L55-L71" {1-9,14-17}
```

A level can be much larger than the screen (the levels of this game are about 120 tiles wide), so `Draw` only draws the tiles that are on the screen. `left` is the tile at the left edge of the screen, and `right` the one at the right edge, which may only be partly visible. The same goes for `top` and `bottom`.

A tile in column `x` and row `y` is at `x * TileSize` and `y * TileSize` in the level, but the screen shows the part of the level that is in the view of the camera. So a tile's position on the screen is its position in the level minus the position of the camera. For example, when the camera is moved 90 pixels to the right, then the tiles need to be drawn 90 pixels to the left, and if the camera is moved 50 pixels up, then the tiles need to be drawn 50 pixels down. So you can think of it like this: It's not the camera that moves, everything else just moves in the opposite direction.

### A Background That Scrolls Slower

A sky in one colour looks boring. The background of each level is a strip of clouds with hills or trees below them. It's drawn behind the level, and repeats to the left and to the right.

<img src="/images/cpp-fast-track-18/backgrounds.png" alt="The backgrounds of the three levels, enlarged, each repeated sideways with one copy outlined. level1.png has green hills and trees under light green clouds, level2.png has pale blue trees under white clouds on a light sky, and level3.png has orange hills with small cacti under an orange sky." width="912" height="340" class="screenshot pixelated" />

<div class="caption">

The backgrounds of the three levels, tiled like in the game. The black outline marks one copy of each image (`level1.png` and `level3.png` are 48 pixels wide, `level2.png` is 96).

</div>

The strip moves slower than the level when the camera moves. Things that are far away, like clouds, seem to move slower than things nearby when you move. That's called *parallax*, and it makes the flat background look far away. In games, this is called [parallax scrolling](https://en.wikipedia.org/wiki/Parallax_scrolling), and many 2D games use several layers that each move at their own speed.

Add a header file `background.hpp`:

```cpp source="tmpl8-part-18/3-camera/src/background.hpp#L1-L23"
```

The `strip` is a `Sprite` with one frame. The top of each strip (in `assets/backgrounds`) is a piece of sky, so the colour of its top-left pixel is the colour of the sky of that background. The constructor takes the file of the strip, so each level will have its own background.

Add `background.cpp`, with the constructor:

```cpp source="tmpl8-part-18/3-camera/src/background.cpp#L1-L9"
```

In the *initializer list* of the constructor (the part after the `:`), `strip` loads the file, and `sky` gets the colour of the first pixel of the strip. The order that the member variables are declared in the class determines the order that they are initialized (even if you change the order in the constructor initializer list). Since `strip` comes before `sky` in the header file, `strip` is ready when `sky` reads its pixel. `& 0xffffff` is a *mask* that keeps the red, green and blue channels of the pixel, and removes its alpha. That's all the constructor has to do, so its body can be left empty.

Below the constructor, add the `Background::Draw` method:

```cpp source="tmpl8-part-18/3-camera/src/background.cpp#L11-L23"
```

`Draw` fills the screen with the color of the sky, and then draws the strip as many times as it takes to fill the width of the screen. The strip moves at 30% of the speed of the camera. The `%` (the remainder after division) makes the strip start again after one strip width, so the first copy always sticks out over the left edge of the screen by 0 to `width - 1` pixels, depending on how far the camera has moved.

The strip is drawn at the bottom of the screen. When the camera moves up, the strip down down, by 30% of the height of the camera above the bottom of the level. That's the `height` of `Draw`.

### Flying Through the Level

There's no player yet, so for now, the arrow keys move the target of the camera. This lets you fly through a level, and look at it before we have the player class. In `play_scene.hpp`, include the headers of the camera and the background, and add the camera, the background and the target:

```cpp source="tmpl8-part-18/3-camera/src/play_scene.hpp#L1-L27" {3-4,23-25}
```

`target` is a position in the level, like the position of the player.

Level 3 is the tallest level, so the scene loads level 3 for now, with the desert background that goes with its sand tiles. In `play_scene.cpp`, include `<algorithm>`, and change the constructor to this:

```cpp source="tmpl8-part-18/3-camera/src/play_scene.cpp#L1-L14" {5,11-13}
```

The constructor puts the target at the bottom-left corner of the level, and the camera is moved there.

In `PlayScene::Tick`, the arrow keys are used to move the target and the camera follows the target:

```cpp source="tmpl8-part-18/3-camera/src/play_scene.cpp#L16-L31" {3-15}
```

The target moves 300 pixels per second. `GetKey` is true as long as a key is held down, so the target keeps moving while you hold an arrow key. `std::clamp` keeps the target in the level, and the camera follows it.

`PlayScene::Draw` draws the background first, the level on top of it, and a red crosshair to show the position of the target:

```cpp source="tmpl8-part-18/3-camera/src/play_scene.cpp#L33-L42" {3-8}
```

The level is drawn through the camera now, and the background needs to know how high the camera is. The level is `level.Height()` pixels high, and the camera can go as low as `level.Height() - ScreenHeight`, so the camera is `level.Height() - ScreenHeight - camera.Y()` pixels above the bottom of the level.

The `target` is a position in the level, so like the tiles, it's drawn at its position minus the position of the camera. Two short red lines make a crosshair there. In the middle of the level, the camera follows the target to keep the crosshair in the middle of the screen. Near the edges of the level, the camera stops, and the crosshair moves away from the middle.

Press <kbd>F5</kbd>, and fly through the level with the arrow keys:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-camera/index.html" title="Level 3 of Alien Jump, with a red crosshair on the camera's target, which the arrow keys move; the desert background scrolls slower than the level" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Fly through level 3 with the arrow keys, and watch the background scroll slower than the level. The red crosshair is the target that the camera follows. Press <kbd>Enter</kbd> on the title screen first. (Click the demo first, so that it gets the keys.)

</div>

## The Player

Time for the star of the game, a little alien in a space helmet. It run, jumps, and falls with the force of gravity. The tiles will become colliders to keep the player from falling through the level or going where it's not supposed to. Like the *physics* in [part 15](/cpp-fast-track-15-physics/), but simpler for this game. A platformer doesn't need bouncing balls or rotation, just boxes that come to a stop when they hit a wall, a floor or a ceiling.

### A Body

The player and the enemies all move through the level in the same way, so they share a `Body`. Add a header file `body.hpp`:

```cpp source="tmpl8-part-18/4-player/src/body.hpp#L1-L23"
```

A body is a box, with its top-left corner at `position`. It moves with its `velocity`, in pixels per second, and it knows if it's standing on the ground. This box is called a *collider*. It's used for the collision detection, and its box often a bit smaller than the sprite (which usually has a bit of empty space around the character).

`Body::Overlaps` checks whether the two boxes of the bodies overlap. Two boxes overlap when each one starts before the other one ends, both on the x axis and on the y axis. If one box is completely to the left of the other one, or completely above it, they don't overlap.

<iframe class="embed embed-demo embed-collision-tests" src="/demos/collision-tests.html?test=bb&mtv=0" title="Drag a box over another box: the intervals of both boxes on the x and the y axis are shown next to the axes; the boxes overlap when both pairs of intervals overlap" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Drag the blue box. Next to the axes, you see the intervals of both boxes: at the bottom on the x axis, and at the left on the y axis. An interval of the blue box turns red when it overlaps the grey one, and the boxes only overlap when both pairs do.

</div>

`Body` is a `struct` instead of a `class`. They're the same, except that the members of a `struct` are `public` by default. A `struct` is a good fit for a group of values that other parts of the code can read and modify directly (without needing getters and setters).

### Solid Tiles

The level decides which tiles are solid. In `level.hpp`, replace `template.hpp` with `body.hpp` (`template.hpp` is already included in `body.hpp` so we don't need to include it twice), and add the functions for collisions and the player's start position:

```cpp source="tmpl8-part-18/4-player/src/level.hpp#L1-L44" {3,24-26,31,35,41}
```

`Level::IsSolid` tells whether the player can stand on a tile, and `Level::HitBox` gives the box of a tile. `Level::Move` moves a body through the level, and the `Level::HitsSolid` is a helper function for the collision. `Level::PlayerStart` returns the player's starting position for the level.

The player's start is the `P` in the level file. Add this at the end of the `Level::Load` function:

```cpp source="tmpl8-part-18/4-player/src/level.cpp#L23-L39" {5-16}
```

The `playerStart` is set to the position of the row (`y`) and column (`x`) where the `P` character is found in the level file. The row and column is multiplied by the `TileSize` to get the start position in screen pixels.

The `P` just determines the player's starting position in the level: it isn't a tile that should be drawn, so it becomes a space.

Below `Level::TileAt`, add the `Level::IsSolid` and `Level::HitBox` methods:

```cpp source="tmpl8-part-18/4-player/src/level.cpp#L48-L64"
```

The player shouldn't be able to pass through the bounds of the level, so for `x` coordinates that are to the left or right of the level bounds, the `IsSolid` method returns true. But above and below the level there's nothing, so the player can jump higher than the top of the level, and fall into a hole and die, so the `y` coordinate isn't checked. Ground tiles (`'#'`, `'*'`, and `'~'`) and crates (`'B'`) are solid.

The `Level::HitBox` returns the box of a level tile at position `x`, and `y`, which is just the whole tile for now. Spike traps will have a smaller hitbox, but we'll fix that later.

### Moving Through the Level

Add the `Level::HitsSolid` method after `Level::GroundFrame` at the bottom of `level.cpp`:

```cpp source="tmpl8-part-18/4-player/src/level.cpp#L127-L142"
```

`HitsSolid` checks the tiles under the bounding box of the body, from the tile of its left edge to the tile of its right edge, and from its top to its bottom.

We need to subtract 0.01 from the `Right()` and `Bottom()` edges because they aren't the last pixel of the box, but the first pixel *after* it. A body that stands on the ground has its `Bottom()` exactly on the top of the ground tile, so without the 0.01, it would hit the ground in every frame. (It's 0.01 and not a whole pixel, because the position of a body is a `float` that is usually somewhere between two pixels.)

<img src="/images/cpp-fast-track-18/edges.png" alt="A body of 14 by 20 pixels standing on a ground tile, enlarged so that every pixel is a square. The last row of pixels of the body is row 35, in tile row 1, which is air. Its Bottom() is 36, the first row of pixels of the ground tile in tile row 2." width="908" height="412" class="screenshot" />

<div class="caption">

A body standing on the ground. Its last row of pixels is in tile row 1, but `Bottom()` is already in tile row 2.

</div>

Below it, add the `Level::Move` method:

```cpp source="tmpl8-part-18/4-player/src/level.cpp#L144-L172"
```

The `Move` method moves a body by its velocity. It does that in two steps, first sideways, and then up or down. After each step, it checks whether the body is in a solid tile. If it is, the body moves back to the edge of that tile, and its velocity in that direction becomes 0. Moving right into a wall puts the right edge of the body against the left edge of the wall tile. Falling onto the ground puts the bottom of the body on the top of the ground tile, and then the body's `onGround` flag gets set to `true`.

Why two steps? When a body moves diagonally into a corner, one check can't tell whether it hit the wall from the side or the floor from above. With two steps, the sideways step only knows about walls, and the vertical step only knows about floors and ceilings. A body that runs along the ground and falls a bit every frame (because of gravity) lands on the ground in the vertical step, and isn't stopped by it in the sideways step.

:::note
`Move` works as long as a body doesn't move more than a whole tile in one frame. A tile is 18 pixels, and the game runs at least at 30 frames per second (that's the limit in `Game::Tick`), so a body can move up to 540 pixels per second. Neither the player nor the enemies move that fast.
:::

### The Player Class

Add a header file `player.hpp`:

```cpp source="tmpl8-part-18/4-player/src/player.hpp#L1-L25"
```

The player has a `body`, and keeps track of which way it's facing. The `Player::Spawn` method puts the player at the starting position.

The sprites of the characters are in `characters.png`. It has 9 frames per row, and the first three rows are the characters of Kenney's pack, facing left. The template's `Sprite` can't draw a frame mirrored, so the next three rows have the same characters facing right. That's why the frame of a character facing right is 27 (3 rows of 9) frames further on. The last six rows have all of them upside down, which you will need later for the enemies when they die.

<img src="/images/cpp-fast-track-18/characters.png" alt="The 9 by 12 frames of characters.png, enlarged, with the frame index in the top-left corner of each frame, from 0 to 107. Rows 0 to 2 (frames 0 to 26) face left: five aliens in space helmets with two frames each, a spiked ball, a crate with a face, a small orange creature, drills, small and big blue blocks, and a flying creature with wings. Rows 3 to 5 (frames 27 to 53) are the same frames facing right, and rows 6 to 8 and 9 to 11 are both of them upside down." width="839" height="923" class="screenshot pixelated" />

<div class="caption">

The frames of `characters.png` (enlarged). The frame of a sprite is its row × 9 + its column, and the same character facing right is always 27 frames further on.

</div>

Add `player.cpp`, with some constants that control how the player moves:

```cpp source="tmpl8-part-18/4-player/src/player.cpp#L1-L18"
```

These constants are in an *unnamed namespace*. Like a `static` function, the names in an unnamed namespace can only be used in this `.cpp` file (they are not exported), so they never clash with names in other source files.

Below the constants, in the same unnamed namespace, add this small helper function:

```cpp source="tmpl8-part-18/4-player/src/player.cpp#L20-L27"
```

The `MoveTowards` function moves `value` towards `target` by `step`, but not further than `target`. We'll use it to move the player's velocity towards `RunSpeed`.

`Player::Spawn` puts the player on its starting position:

```cpp source="tmpl8-part-18/4-player/src/player.cpp#L29-L36"
```

The body is smaller than the 24×24 sprite. The start is the top-left corner of the `P` tile, so the body is placed in the middle of that tile, with its feet on the bottom of the tile.

<img src="/images/cpp-fast-track-18/body.png" alt="The green alien facing right, standing on a ground tile, enlarged so that every pixel is a square. The P tile where it starts is outlined in orange. The body, a blue box of 14 by 20 pixels, is in the middle of the P tile with its bottom on the bottom of the tile. The sprite of 24 by 24 pixels, outlined with a grey dashed line, is centred on the body with its bottom on the bottom of the body, and sticks out above and beside the tile." width="808" height="404" class="screenshot" />

<div class="caption">

The player on its start tile. The body (blue) is smaller than the sprite (grey), so the empty space around the alien and the edge of its helmet don't bump into walls.

</div>

`Player::Tick` moves the player:

```cpp source="tmpl8-part-18/4-player/src/player.cpp#L38-L59"
```

The arrow keys, or <kbd>A</kbd> and <kbd>D</kbd>, give the horizontal direction. These are *scancodes*, the positions of the keys on the keyboard, not what is printed on them (see [Scancodes and keycodes](/cpp-fast-track-14-fileio/#scancodes-and-keycodes) in part 14). The keys for moving are chosen for where they are on the keyboard, so a keyboard with a different layout has the same position.

The player doesn't start and stop instantly, but speeds up and slows down with an acceleration using the `MoveTowards` function. In the air, the acceleration is lower, so the player has less control there, but not none. That's how the players of most platformers expect it to be.

A jump can only start when the player is on the ground, and gives the player an upward velocity (a -y, because y increases downwards in screen space). Gravity pulls the velocity down a bit in every frame, until the player falls at `MaxFallSpeed`. Then `Move` moves the player through the level and performs collision detection.

`Player::Draw` draws the sprite, taking the position of the camera into account:

```cpp source="tmpl8-part-18/4-player/src/player.cpp#L61-L70"
```

The sprite is centred horizontally at the position of the body, and its bottom is at the bottom of the body, so that the feet of the alien are on the ground. The `x` and `y` coordinate are computed so that they represent the top-left corner where the sprite should be drawn on screen.

:::caution
You won't see the player in the game yet. Nothing spawns it, moves it or draws it until you add it to the play scene, at the end of the next section.
:::

### Seeing the Colliders

The collisions happen with the bounding boxes that you can't see, which makes them hard to check if they are correct. Does the player stand on the ground, or does it float a pixel above it? It helps to show the boxes. In this section, we'll add some debug output to show the colliders by pressing <kbd>C</kbd> on the keyboard.

In `play_scene.hpp`, include `player.hpp` and add the player, the sprite of the characters, and the collider view. The level now loads level 1. Change `play_scene.hpp` to this:

```cpp source="tmpl8-part-18/4-player/src/play_scene.hpp#L1-L32" {6,22,26,28-30}
```

The `characters` sprite sheet has 9 frames on a row, and 12 rows. `showColliders` is `false` at the start, so the boxes only show after you press <kbd>C</kbd>.

In `play_scene.cpp`, remove the `#include <algorithm>`. We don't need it anymore. The constructor now puts the player at its start, and the camera moves to the player:

```cpp source="tmpl8-part-18/4-player/src/play_scene.cpp#L1-L12" {9-11}
```

`level.Load` reads the player's starting position (`'P'`) of the level, so the player can be spawned on the right location.

In `PlayScene::Tick`, remove the code for the arrow keys, because the player updates it's own movement, and the camera follows the player instead of `target`:

```cpp source="tmpl8-part-18/4-player/src/play_scene.cpp#L14-L24" {3-4,6-10}
```

<kbd>C</kbd> turns the collider view on and off. Since we want the physical `'C'` character to toggle the **c**olliders, (not the virtual scan code), we use the `Game::KeyFor` function to convert the <kbd>C</kbd> key to the virtual scan code. A player that falls out of the bottom of the level starts at the beginning again.

`PlayScene::Draw`, remove the crosshair, because the camera follows the player now. Draw the player after the level, so that it's in front of it, and the colliders after that:

```cpp source="tmpl8-part-18/4-player/src/play_scene.cpp#L26-L33" {5-7}
```

`characters` is the sprite with all the characters in it, and the player picks its own frame to draw from it.

Add `PlayScene::DrawColliders` at the bottom of the file:

```cpp source="tmpl8-part-18/4-player/src/play_scene.cpp#L35-L54"
```

`draw` (line 39) is a *lambda* (an unnamed function), that you can make in the scope of another function (like a nested function in other programming languages). `[&]` lets it *capture* the variables around it, like `screen`, `cameraX` and `cameraY`, by reference. It draws the outline of a box, at its place on the screen. `DrawColliders` draws the solid tiles on the screen in green, and the body of the player in magenta.

:::note[Why a lambda?]
`draw` could also be a free function, but then it would need the `screen` and the position of the camera to be passed as parameters to the function, and every call would have to pass them: `draw(screen, cameraX, cameraY, level.HitBox(x, y), 0x00c000)`. The lambda captures these variables from the local scope, so each call only passes what changes for each `draw` call: the box and its colour. And because `draw` is only useful inside `DrawColliders`, it lives there, instead of adding a name to the scope of the file despite nothing else using it. See [lambda expressions](https://www.learncpp.com/cpp-tutorial/introduction-to-lambdas-anonymous-functions/) on Learn C++ for more.
:::

Press <kbd>F5</kbd> to debug the game in Visual Studio. Use the arrow keys or <kbd>A</kbd> and <kbd>D</kbd> to run, use <kbd>Space</kbd> to jump onto the crates, and press <kbd>C</kbd> to toggle the colliders:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-player/index.html" title="The alien runs and jumps through level 1; C shows the solid tiles in green and the player's collider in magenta" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Run with the arrows or <kbd>A</kbd> and <kbd>D</kbd>, and jump with <kbd>Space</kbd>. <kbd>C</kbd> shows the colliders. (Click the demo first, and press <kbd>Enter</kbd> on the title screen.)

</div>

## A Better Jump

The player can jump now, but try to jump over the holes and onto the crates, and you'll notice that it doesn't feel great. Sometimes you press <kbd>Space</kbd> and nothing happens unless the player is exactly on the ground. Every jump has the same height, and the alien doesn't move its legs. Players don't know *why* a game feels good or bad, but they feel it right away. Three small tricks that most platformers use make a big difference.

**Coyote time.** When you run off a ledge and press jump a moment too late, the player is already in the air, so nothing happens. That feels unfair, because to you, the alien was still on the ledge. With coyote time, the player can still jump for a short time (a tenth of a second) after running off a ledge. It's named after [Wile E. Coyote](https://en.wikipedia.org/wiki/Wile_E._Coyote_and_the_Road_Runner) in the cartoons, who runs off a cliff and only falls when he looks down.

**A jump buffer.** When you press jump a moment *before* the player lands, nothing happens either, because the player isn't on the ground yet. A jump buffer remembers the press for a tenth of a second, and jumps as soon as the player lands.

**A variable jump height.** When you let go of the jump key while the player still goes up, the upward speed is cut in half. A tap makes a small hop, and holding the key makes a high jump, so you can control how high you jump.

<iframe class="embed embed-demo embed-jump-tweaks" src="/demos/jump-tweaks/index.html" title="The alien runs and jumps over two gaps. Coyote time, the jump buffer and the variable jump height can each be turned off; bars show the two timers, and a message says when a tweak saved a jump, or when a jump was missed that a tweak would have saved." loading="lazy" allowfullscreen></iframe>

<div class="caption">

Run with the arrows or <kbd>A</kbd> and <kbd>D</kbd>, and jump with <kbd>Space</kbd>. Jump a moment after you run off a ledge, or press jump just before you land, and the message tells you which tweak saved the jump. Turn a tweak off to feel the difference, and use slow motion to see the timers run out. (Click the demo first, so that it gets the keys.)

</div>

In `player.hpp`, add two timers and the time for the animation:

```cpp source="tmpl8-part-18/5-jump/src/player.hpp#L21-L27" {4-6}
```

`coyoteTime` and `jumpBuffer` are the timers, in seconds. They count down to 0, and while they're greater than 0, they're active.

In `player.cpp`, add the times of coyote time and the jump buffer to the constants:

```cpp source="tmpl8-part-18/5-jump/src/player.cpp#L11-L20" {9-10}
```

Both are a tenth of a second. That's long enough to make a late or early press count, and short enough that you don't really notice it.

`Player::Spawn` resets the new members:

```cpp source="tmpl8-part-18/5-jump/src/player.cpp#L31-L39" {8}
```

`coyoteTime = jumpBuffer = animationTime = 0` gives all three the value 0.

In `Player::Tick`, replace the jump:

```cpp source="tmpl8-part-18/5-jump/src/player.cpp#L54-L73" {1,4-9,11-15,19}
```

The two timers count down. Pressing jump starts the jump buffer timer at `JumpBufferTime`, and standing on the ground keeps coyote timer at `CoyoteTime`. The player jumps when both are above 0, which means that jump was pressed less than 0.1 seconds ago, and the player was on the ground less than 0.1 seconds ago. In the normal case, you press jump while you stand on the ground, and both are true right away. After a jump, both timers get reset to 0, so the same press can't make a second jump.

When the jump key is released while the player is still moving up (`velocity.y < 0`), the velocity is cut in half, and gravity stops the jump sooner. The height of a jump grows with the square of its speed, so a jump that is released right away is only a quarter as high as a full one.

<img src="/images/cpp-fast-track-18/jump-heights.png" alt="A graph of the height of the player in pixels against the time since the jump in seconds. With the key held, the jump is a curve that reaches 62 pixels after 0.35 seconds and lands after 0.7 seconds. When the key is released after 0.15 seconds, the curve bends away at that moment and only reaches 46 pixels, landing after 0.55 seconds. Released after 0.05 seconds, it reaches 27 pixels and lands after 0.43 seconds." width="940" height="480" class="screenshot" />

<div class="caption">

The height of a jump, with the numbers of the game. All three jumps start the same, until the key goes up (the circles). From there, the upward speed is half of what it was, and the jump bends over sooner.

</div>

At the end of `Tick`, the animation time goes up with the `deltaTime`.

Now let the alien move its legs. Frame 0 of `characters.png` stands still, and frame 1 has one foot forward. Change `Player::Draw` to this:

```cpp source="tmpl8-part-18/5-jump/src/player.cpp#L75-L91" {3-11}
```

While in the air, the alien always shows frame 1, and on the ground, it switches between frame 0 and 1 at a speed of eight frames per second. `animationTime * 8` counts up by 8 every second, and `% 2` makes it flip between 0 and 1 (since there are only 2 frames in the animation).

Press <kbd>F5</kbd> to debug the game in Visual Studio. Watch the player animate and try to play with coyote time, jump buffer, and variable jump height:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-jump/index.html" title="The alien runs with a walking animation, and jumps higher when the jump key is held longer" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Tap <kbd>Space</kbd> for a small hop, or hold it for a high jump. (Click the demo first, and press <kbd>Enter</kbd> on the title screen.)

</div>

:::tip
The constants at the top of `player.cpp` decide how the game feels. Try a lower `Gravity` for floaty jumps, a higher `Acceleration` for snappy running, or a `CoyoteTime` of 0 to feel what it's like without coyote time. Tweaking these numbers until the game feels right is a big part of making a platformer fun.
:::

## Coins, Spikes and the Flag

Now it's time to make it a game, with something to collect, something to avoid, and a goal. The player collects the coins, loses a life on the spikes or in a hole, and goes to the next level at the flag. When all lives are gone, it's game over.

### Hit Boxes

The coins, spikes and the flag aren't solid, so `Level::Move` doesn't stop the player from moving through them. Instead, the `PlayScene` checks which of these tiles the player touches. But, unlike the ground tiles, the spike sprites only fill the lower half of the tile. Losing a life by touching the empty part above them would feel unfair. And a coin sprite is much smaller than its tile too. So each of these tiles gets a smaller *hit box* that only covers the part of the tile that the player touches.

In `level.hpp`, add the `Tick` and `SetTile` methods, and a timer (`time`) for the animated sprites:

```cpp source="tmpl8-part-18/6-pickups/src/level.hpp#L18-L45" {4,8,27}
```

The coins spin, and the flag waves, so the level keeps track of the `time` and is updated by `deltaTime` in the `Level::Tick` function. At the end of `Load`, the time starts at 0 again:

```cpp source="tmpl8-part-18/6-pickups/src/level.cpp#L31-L40" {9}
```

This way, the animations are restarted at the beginning of every level new level.

Below `Level::TileAt`, add the `Level::SetTile` method, which the scene will use to remove a coin that the player collected later:

```cpp source="tmpl8-part-18/6-pickups/src/level.cpp#L49-L53"
```

Like `Level::TileAt`, it first checks that the `x`, and `y` coordinates are in the level. A tile outside the level is ignored.

Change the `Level::HitBox` method. The spikes (`'^'`)and the coins (`'C'`) get smaller hit boxes to better fit the sprite image:

```cpp source="tmpl8-part-18/6-pickups/src/level.cpp#L64-L83" {1-2,8-18}
```

The spikes of `tiles.png` are 16 pixels wide and 7 pixels high, at the bottom of their tile. `box.position += vec2(1, 11)` moves the box 1 pixel to the right and 11 pixels down.

In `Level::Frame`, the coin and the flag switch between two frames using the `flip` variable:

```cpp source="tmpl8-part-18/6-pickups/src/level.cpp#L85-L104" {4,9,11}
```

`flip` is either 0 or 1, and changes at a rate of 4 Frames Per Second (FPS), so a coin switches between its two frames 151 and 152, and the flag between 111 and 112.

<img src="/images/cpp-fast-track-18/tiles.png" alt="The 20 by 9 tiles of tiles.png, enlarged, with the row and column numbers. The two frames of the flag F are in row 5, columns 11 and 12 (frames 111 and 112), and the two frames of the coin C are in row 7, columns 11 and 12 (frames 151 and 152). The other tiles that the level uses are labelled with their character, and the rest are dimmed." width="749" height="371" class="screenshot pixelated" />

<div class="caption">

The tiles of `tiles.png` again (enlarged). The two frames of the flag `F` are in row 5 (frames 111 and 112), and the two frames of the coin `C` are in row 7 (frames 151 and 152), both in columns 11 and 12.

</div>

### Lives, Coins and Levels

The play scene keeps the score, and goes through the levels. Change `play_scene.hpp`:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.hpp#L1-L49" {17,24,26-30,39,42-47}
```

`LevelCount` is the number of levels in the `assets/levels` folder. The `State` enum says what the scene is doing. While the player plays, the state is `State::Playing`. After dying, the state becomes `State::Dying` for a moment, and the player sprite blinks before restarting the level. After touching the flag, the state becomes `State::Finished` for a moment, before the next level starts. `waitTime` is how much time the game waits in the `State::Dying` and `State::Finished` states before going to the next state.

`enum class` is a *scoped enumeration*. Its values are written as `State::Playing` instead of just `Playing`, so they can't clash with other names, and, unlike *unscoped enumerations*, `State` can't be implicitly converted to an `int` by accident.

`icons` is a second sprite of `tiles.png`, for the heart and the coin at the top of the screen. It's the same sprite that is loaded in the `Level` class but we'll just load it again for the UI icons that are drawn to the screen by the `PlayScene` class.

<img src="/images/cpp-fast-track-18/play-scene-tiles.png" alt="The 20 by 9 tiles of tiles.png, enlarged, with the row and column numbers. Only two tiles are highlighted, and the others are dimmed: the red heart in row 2, column 4, labelled 44, and the coin in row 7, column 11, labelled 151." width="749" height="349" class="screenshot pixelated" />

<div class="caption">

The frames of `tiles.png` that the `icons` sprite draws (enlarged): the heart (frame 44) for each life, and the coin (frame 151) in front of the number of coins.

</div>

In `play_scene.cpp`, include `menu_scene.hpp` (the game goes back to the main menu screen when it's game over) and `<format>` which includes the `std::format` function which is used to format the level file to load. The level now starts in the `PlayScene::StartLevel` method, so that the scene can start the next level . The constructor only calls it:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L1-L13" {4,6,12}
```

Below the constructor, add `PlayScene::StartLevel` method:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L15-L23"
```

The `std::format` function builds a string from a *format string*, and puts the values into the `{}`s. For `levelNumber` 2, `std::format("assets/levels/level{}.txt", levelNumber)` makes `"assets/levels/level2.txt"`. Every level has its own background too, so `StartLevel` makes a new `Background` with the background strip of the level, and assigns it to the `background` member variable.

`coinsAtStart` (on line 21) remembers how many coins the player had when completing the previous level. When the player dies, the coins are reset to the number of coins the player had when starting the current level.

`PlayScene::Tick` is going to use three new functions:

1. `PlayScene::Die`,
2. `PlayScene::AfterWait`
3. `PlayScene::TouchTiles`.

Add them first, between the `PlayScene::StartLevel` and `PlayScene::Tick` methods.

Below `PlayScene::StartLevel`, add `PlayScene::Die`:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L25-L32"
```

The player can only die while in the `Playing` state. Without that check, a player who falls in between two spike tiles in the same frame would lose two lives!

Below `PlayScene::Die`, add `PlayScene::AfterWait`:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L34-L51"
```

`AfterWait` is called from `Tick` when the `waitTime` has passed after dying or after touching the flag. After dying, the game is over and returns to the main menu screen when there are no lives left. Otherwise, the `coins` are reset to the number of coins the player had at the start of the level, and the level starts again.

After the player touches the flag, `++levelNumber` goes to the next level. The `++` in front is a *pre-increment*, which adds 1 *before* the comparison is made, so after the last level, the game returns to the main menu scene too. Later, we'll add a game over scene that is shown if the player dies or finishes the last level.

Below `PlayScene::AfterWait`, add `PlayScene::TouchTiles`:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L53-L78"
```

The two loops go through every tile that the player's body overlaps, from the tile of its top-left corner to the tile of its bottom-right corner. The body is 14×20 pixels and a tile is 18×18, so that's at most 6 tiles (2 columns and 3 rows). The `- 0.01f` keeps a body that ends exactly on the edge of a tile from also counting the next tile.

For each of these tiles, `TouchTiles` checks whether the body overlaps the hit box of the tile. If the player is touching a coin (`'C'`), it is collected and removed from the level, spikes (`'^'`) kill the player, and the flag (`'F'`) (or its pole (`'|'`)) finishes the level.

Now change `PlayScene::Tick` to use the new functions we just created:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L80-L100" {6-13,16-17,19}
```

The `level` ticks all the time, so the coins keep spinning. But while the scene waits, after dying or after touching the flag, the player doesn't move anymore, and `AfterWait` is called when the `waitTime` reaches 0. `TouchTiles` checks what the player touches (a coin, a spike, or the flag), and falling out of the bottom of the level now costs a life.

### Blinking and the HUD

In `PlayScene::Draw`, the player blinks after dying, and the *HUD* (the *heads-up display*, the information on top of the screen) shows the lives, the coins and the level number:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L102-L113" {5-6,11}
```

`waitTime * 10` counts down by 10 every second, so `% 2` switches between 0 and 1 ten times per second. The player is only drawn when not dead or when it's 0, which makes it blink when it is dead.

`PlayScene::DrawColliders` shows the hit boxes for the spikes, coins, and flag, in the colour depending on the type of object:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L115-L141" {1-2,15,18-23}
```

The spikes colliders are drawn red, because they hurt. The coins are yellow, and the flag and its poles are blue.

At the bottom of the file, add the `PlayScene::DrawHud` method:

```cpp source="tmpl8-part-18/6-pickups/src/play_scene.cpp#L143-L158"
```

The HUD draws a heart for each life, and below the hearts a coin with the number of coins. The level number is drawn in the top-right corner. `Text::Width` gives the width of the text with 6 pixels of padding on the right edge of the screen.

Press <kbd>F5</kbd> in Visual Studio. You should be able to play all three levels. Press <kbd>C</kbd> to see the hit boxes of the spikes and the coins:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-pickups/index.html" title="Alien Jump with coins to collect, spikes, lives, a flag at the end of each level and a HUD" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Collect the coins, avoid the spikes and the holes, and reach the flag. (Click the demo first, and press <kbd>Enter</kbd> on the title screen.)

</div>

## Enemies

A platformer needs enemies. Alien Jump has two kinds: a *walker* is a little robot that walks back and forth on a platform, and a *flyer* is a bat-like creature that flies back and forth while it bobs up and down. Touching an enemy costs a life, unless you jump on top of it. Then it's squashed, and it falls off the screen upside down, like in the old platformers.

### Walls

A walker turns around when it walks into a wall, so it has to know when that happens. In `body.hpp`, add a flag for it:

```cpp source="tmpl8-part-18/7-enemies/src/body.hpp#L8-L14" {7}
```

`Level::Move` will set it, a bit further down.

### The Enemy Class

Add a header file `enemy.hpp`:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.hpp#L1-L36"
```

Both kinds of enemy are an `Enemy`, with a `Kind` that says whether it walks or flies. They have a lot in common (a body, a sprite, dying when squashed), and they only differ in how they move and which frames they show. A `Kind` and two functions, `Walk` and `Fly`, are enough for that.

:::note
Another way to do this is a base class `Enemy` with a virtual function `Move`, and a class for each kind of enemy that derives from it, like the scenes. That's a good choice when the kinds of enemies are very different, or when there are many of them. For two kinds that differ in a few lines, an `enum` keeps the code simpler, and the enemies can be stored in a plain `std::vector<Enemy>`.
:::

`Squash` is called when the player jumps on the enemy. A squashed enemy is *dying*. It falls off the screen, and it's gone (`IsGone`) when it's below the bottom of the screen.

Add `enemy.cpp`, with the numbers that make the enemies move:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L1-L21"
```

Like the numbers of the player, they're in an unnamed namespace, so the `Gravity` of the enemies doesn't clash with the `Gravity` in `player.cpp`. The enemies walk and fly a lot slower than the player runs, so that the player can get past them.

The constructor sets up the body:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L23-L38"
```

A walker stands on the bottom of its tile, like the player. A flyer starts in the middle of its tile, and remembers that position as the middle of its flight. `vec2(Level::TileSize)` is a `vec2` with the tile size as both its x and its y.

<img src="/images/cpp-fast-track-18/enemy-bodies.png" alt="Frames 18 and 19 (the walking robot) and frames 24 and 25 (the bat flapping its wings) of characters.png, enlarged so that every pixel is a square, each inside a dashed outline of its 24 by 24 sprite. The walker's body, a red box of 16 by 12 pixels, is in the middle at the bottom of the sprite, around the robot's lower half and its feet. The flyer's body, a red box of 14 by 12 pixels, is in the middle of the sprite, around the bat's body, and the tips of its wings stick out." width="768" height="300" class="screenshot light-only" /><img src="/images/cpp-fast-track-18/enemy-bodies-dark.png" alt="Frames 18 and 19 (the walking robot) and frames 24 and 25 (the bat flapping its wings) of characters.png, enlarged so that every pixel is a square, each inside a dashed outline of its 24 by 24 sprite. The walker's body, a red box of 16 by 12 pixels, is in the middle at the bottom of the sprite, around the robot's lower half and its feet. The flyer's body, a red box of 14 by 12 pixels, is in the middle of the sprite, around the bat's body, and the tips of its wings stick out." width="768" height="300" class="screenshot dark-only" />

<div class="caption">

The frames of the walker and the flyer (enlarged), with their bodies in red, the colour that `DrawColliders` uses for them. The bodies are smaller than the sprites, so the player has to really touch an enemy to get hurt.

</div>

`Squash` makes the enemy hop up a bit:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L40-L45"
```

From now on, the enemy is dying. A velocity of −150 sends it up a bit first, before gravity pulls it down.

`Tick` moves the enemy:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L47-L59"
```

A dying enemy falls with gravity, but it isn't moved with `Level::Move`, so it falls right through the ground and off the screen. The others walk or fly.

### Walking

Add `Walk`:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L61-L76"
```

A walker walks in the direction it faces, falls with gravity, and turns around when it walks into a wall. It also turns around at the edge of a platform, so that it doesn't walk off it. It checks the tile just in front of its feet, one pixel past its front edge and one pixel below its bottom. If that tile isn't solid, there's no ground there, and the walker turns around.

### Flying

Add `Fly`:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L78-L92"
```

A flyer goes back and forth like a walker, but without gravity, and it turns around at two tiles to either side of its start, or at a wall.

It also goes up and down along a *sine wave*. `std::sin` goes smoothly from 0 up to 1, down to −1 and back to 0, every 2π (about 6.28). `animationTime * FlyBobSpeed` goes up by 2.5 every second, so a flyer goes up and down once every 2.5 seconds. Multiplied by `FlyHeight`, the flyer goes 1.5 tiles above and below its start. The y position is set directly, not with `Level::Move`, so a flyer must have room to fly. That's up to whoever designs the level.

### Drawing the Enemies

Add `Draw`:

```cpp source="tmpl8-part-18/7-enemies/src/enemy.cpp#L94-L111"
```

A walker switches between frames 18 and 19 six times per second, and a flyer flaps its wings with frames 24 and 25 eight times per second. Like the player, the frames facing right are 27 frames further on. The upside-down frames are another 54 frames further, in the bottom half of `characters.png`. The walker stands on its feet, and the flyer is centred on its body.

### Enemies in the Level

The level file says where the enemies start, with an `E` for a walker and a `W` for a flyer. In `level.hpp`, include `enemy.hpp`, and add a `struct` for the start of an enemy, above the `Level` class:

```cpp source="tmpl8-part-18/7-enemies/src/level.hpp#L1-L19" {4,14-19}
```

An `EnemyStart` is the kind of an enemy and the position where it starts. The level only reads the file, so it remembers where the enemies start, and the play scene makes the enemies.

Further down, add a list of the starts of the enemies, and a function that gives it:

```cpp source="tmpl8-part-18/7-enemies/src/level.hpp#L38-L56" {5,16}
```

`EnemyStarts` returns a `const` reference to the list, so the scene can read it without making a copy, but it can't change it.

In `Load`, look for the enemies as well as the player:

```cpp source="tmpl8-part-18/7-enemies/src/level.cpp#L27-L46" {1-2,7,9-15}
```

`enemyStarts.push_back({ Enemy::Kind::Walker, position })` makes an `EnemyStart` from the values between the braces, in the order of its members, and adds it to the list. `continue` skips the rest of the loop for the other characters, so only the `P`, `E` and `W` tiles become a space.

At the bottom of the file, `Move` sets `hitWall`:

```cpp source="tmpl8-part-18/7-enemies/src/level.cpp#L170-L184" {4,14}
```

At the start of every move, `hitWall` becomes `false`. It only becomes `true` when the sideways step ran into a solid tile, and the body was moved back to its edge. A body that stands on the ground doesn't hit a wall, because the vertical step is the one that stops it there.

### Stomping

Jumping on an enemy makes the player bounce off it. In `player.hpp`, add `Bounce`:

```cpp source="tmpl8-part-18/7-enemies/src/player.hpp#L12-L20" {8}
```

It's `public`, because the play scene calls it when the player lands on an enemy.

In `player.cpp`, add it below `Tick`:

```cpp source="tmpl8-part-18/7-enemies/src/player.cpp#L75-L78"
```

The bounce is a jump at 70% of the speed of a normal jump, so the player flies up off the enemy.

In `play_scene.hpp`, include `enemy.hpp` and `<vector>`, and add the enemies and `TouchEnemies`:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.hpp#L1-L10" {5,10}
```

`<vector>` is the header of `std::vector`, which holds the enemies. Further down, in the `private` part of the class, declare `TouchEnemies` below `TouchTiles`, and add the vector of enemies below the player:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.hpp#L26-L41" {6,15}
```

The number of enemies is different in every level, and they disappear when they're squashed, so they're in a `std::vector`, which can grow and shrink.

In `play_scene.cpp`, `StartLevel` makes the enemies of the level:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.cpp#L15-L26" {6-8}
```

`emplace_back` makes a new `Enemy` at the end of the vector, with the values that you give it as the arguments of its constructor. `enemies.clear()` removes the enemies of the previous try first.

Below `TouchTiles`, add `TouchEnemies`:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.cpp#L83-L106"
```

When the player touches an enemy, what happens depends on how. If the player falls (a positive y velocity), and the bottom of the player is in the top half of the enemy, the player landed on it. The enemy is squashed, and the player bounces. Any other touch costs a life. Dying enemies are skipped, so a squashed enemy can't hurt you on its way down.

`std::erase_if` removes the enemies from the vector for which the lambda returns `true`, which are the ones that fell off the bottom of the screen. `[bottom]` *captures* `bottom`, so that the lambda can use it.

In `Tick`, move the enemies, and call `TouchEnemies` to check whether the player touches one:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.cpp#L122-L130" {2-3,5}
```

The enemies move before the player is checked against them, so the player always touches the enemies where they are in this frame.

In `Draw`, draw the enemies after the level, and before the player:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.cpp#L133-L146" {5-6}
```

The enemies are drawn with the same `characters` sprite as the player. Because the player is drawn last, it's in front of an enemy that it jumps on.

And `DrawColliders` shows the enemies too:

```cpp source="tmpl8-part-18/7-enemies/src/play_scene.cpp#L173-L179" {1-5}
```

They're red, because they hurt. A dying enemy can't hurt you anymore, so it gets no box.

Press <kbd>F5</kbd>, and stomp on some enemies:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-enemies/index.html" title="Alien Jump with walking robots and flying bats; jumping on an enemy squashes it, and it falls off the screen upside down" loading="lazy" allowfullscreen></iframe>

<div class="caption">

Jump on the enemies to squash them. Touching them any other way costs a life. (Click the demo first, and press <kbd>Enter</kbd> on the title screen.)

</div>

## Sound

The game plays, but it's silent. A jump, a coin and a squashed enemy should all make a sound, and some music makes a big difference. The game plays its sounds with the [Audio](https://github.com/3dgep/Audio) library, which [part 17](/cpp-fast-track-17-audio/) explains in detail. If you did part 17, you know these steps. Otherwise, here's the short version.

### Adding the Audio Library

Go to the [releases of the Audio library](https://github.com/3dgep/Audio/releases/tag/v2.1.1), and download `Audio-2.1.1-windows-x64-static.zip`. Extract it, make a new folder `Audio` in the `lib` folder of your project (next to the `SDL3` folder), and copy the `include` and `lib` folders of the zip file into it:

```txt
Part 18
├── lib
│   ├── Audio
│   │   ├── include
│   │   └── lib
│   │       ├── Debug
│   │       └── Release
│   ├── SDL3
│   └── stb
└── ...
```

In the **Solution Explorer**, right-click the `tmpl8` project, and select **Properties**. Set **Configuration** to **All Configurations** and **Platform** to **x64** at the top. Then:

1. In **C/C++** > **General**, add this line to **Additional Include Directories**:

   ```txt
   $(SolutionDir)lib\Audio\include
   ```

   <img src="/images/cpp-fast-track-17/02-include-directories.png" alt="The tmpl8 Property Pages at C/C++ > General, for All Configurations, with the Additional Include Directories window open. Below $(ProjectDir), $(SolutionDir) and the folders of SDL and stb, the new line $(SolutionDir)lib\Audio\include is selected." width="1198" height="817" class="screenshot" />

   <div class="caption">

   The Audio library's include folder, added to the Additional Include Directories. (This screenshot is from part 17, so it says `Part 17` where your folder is `Part 18`.)

   </div>

2. In **Linker** > **General**, add this line to **Additional Library Directories**:

   ```txt
   $(SolutionDir)lib\Audio\lib\$(Configuration)
   ```

   <img src="/images/cpp-fast-track-17/03-library-directories.png" alt="The tmpl8 Property Pages at Linker > General, for All Configurations, with the Additional Library Directories window open. Below $(SolutionDir)lib\SDL3\lib\x64, the new line $(SolutionDir)lib\Audio\lib\$(Configuration) is selected." width="1203" height="858" class="screenshot" />

   <div class="caption">

   The Audio library's library folder, added to the Additional Library Directories.

   </div>

3. In **Linker** > **Input**, add a line with `Audio.lib` to **Additional Dependencies** (below `SDL3.lib`).

   <img src="/images/cpp-fast-track-17/04-additional-dependencies.png" alt="The tmpl8 Property Pages at Linker > Input, for All Configurations, with the Additional Dependencies window open. Below SDL3.lib, the new line Audio.lib is selected." width="1220" height="817" class="screenshot" />

   <div class="caption">

   `Audio.lib`, added to the Additional Dependencies.

   </div>

Click **OK**. If the game doesn't build after the next steps, [part 17](/cpp-fast-track-17-audio/#a-first-sound) has a table of the errors that a wrong setting gives, and how to fix them.

### The Sounds Class

All the sounds of the game are in one class. Add a header file `sounds.hpp`, and start with a list of the sound effects:

```cpp source="tmpl8-part-18/8-sound/src/sounds.hpp#L1-L10"
```

`Effect` lists the sound effects. The game plays an effect by its name, like `Effect::Jump`, so it never has to know the file of the sound. `Count` isn't a sound. It's the number of effects, because the values of an `enum` count up from 0, and it comes after the last one. `Select` and `Confirm` are for the menus, later on.

Below `Effect`, add the `Sounds` class:

```cpp source="tmpl8-part-18/8-sound/src/sounds.hpp#L12-L35"
```

The sounds play through two *groups*. An `Audio::Group` is like a channel on a mixing desk. Its volume applies to every sound in it, so the game can make all the effects softer, or all the music, with one call. That's what the settings screen will need.

The effects are in a `std::array`, an array with a fixed size that knows its size. `static_cast<int>(Effect::Count)` turns the `enum class` value into a number, which an `enum class` doesn't do by itself.

Add `sounds.cpp`, with the constructor:

```cpp source="tmpl8-part-18/8-sound/src/sounds.cpp#L1-L18"
```

The constructor loads every effect from `assets/sounds`, in the order of the `Effect` values, into the effects group. The music goes into the music group, as `Type::Music`. Music is long, so it isn't loaded into memory all at once, but *streamed* (read from the file a bit at a time while it plays). Both songs loop.

Add `Play`:

```cpp source="tmpl8-part-18/8-sound/src/sounds.cpp#L20-L24"
```

`Play` plays a *one-shot* of an effect, a copy of the sound that plays until it ends. When you collect three coins in a row, each coin plays its own copy, and they don't cut each other off.

Add `PlayMusic` and `StopMusic`:

```cpp source="tmpl8-part-18/8-sound/src/sounds.cpp#L26-L40"
```

Only one song plays at a time. `currentMusic` points to the song that's playing, so `PlayMusic` can stop it before it starts another one, and doesn't start a song again that's already playing. `replay` starts a song at the beginning.

Finally, add the two functions that set the volume:

```cpp source="tmpl8-part-18/8-sound/src/sounds.cpp#L42-L51"
```

The volumes are in percent, from 0 to 100, and the library wants a number from 0 to 1, so they're divided by 100. That's `100.0f` and not `100`, because `70 / 100` is a division of two `int`s, which gives 0.

### Playing the Sounds

The game owns the sounds, like the text. In `game.hpp`, include `sounds.hpp`:

```cpp source="tmpl8-part-18/8-sound/src/game.hpp#L1-L11" {6}
```

The game has a `Sounds` member, so it needs the whole class, not only a forward declaration. Then add the sounds below the text, and `GetSounds` below `GetText`:

```cpp source="tmpl8-part-18/8-sound/src/game.hpp#L46-L57" {4,10}
```

The game loads all the sounds once, when it starts, and every scene plays them through `GetSounds`. That way, the music can keep playing when the game switches to another scene.

The title screen plays the menu music. That needs a constructor in `menu_scene.cpp`, so in `menu_scene.hpp`, change the constructor into a declaration:

```cpp source="tmpl8-part-18/8-sound/src/menu_scene.hpp#L11-L21" {4}
```

The constructor only has a declaration now, with a `;` instead of a body. Add the constructor to `menu_scene.cpp`, above `Tick`:

```cpp source="tmpl8-part-18/8-sound/src/menu_scene.cpp#L6-L11" {3-6}
```

It stores the game, like before, and starts the menu music.

In `play_scene.cpp`, the level music starts with every level:

```cpp source="tmpl8-part-18/8-sound/src/play_scene.cpp#L15-L27" {12}
```

Dying and the flag stop the music (you'll add that next), so the music starts at the beginning with every try and every level.

`Die` stops the music, and plays the sound of losing a life:

```cpp source="tmpl8-part-18/8-sound/src/play_scene.cpp#L29-L38" {8-9}
```

The music stops first, so the sound of losing a life isn't drowned out by it.

When the last life is gone, `AfterWait` plays a short jingle:

```cpp source="tmpl8-part-18/8-sound/src/play_scene.cpp#L40-L49" {7}
```

The jingle keeps playing while the game switches to the title screen. A one-shot plays until it ends, also when the scene that played it is gone.

In `TouchTiles`, a coin plays a sound, and the flag stops the music and plays a fanfare:

```cpp source="tmpl8-part-18/8-sound/src/play_scene.cpp#L70-L85" {6,13-15}
```

The fanfare takes about 5 seconds, so the scene waits that long before it starts the next level.

In `TouchEnemies`, a squashed enemy makes a sound:

```cpp source="tmpl8-part-18/8-sound/src/play_scene.cpp#L99-L104" {5}
```

The sound plays together with the squash and the bounce, so you hear it at the moment you land on the enemy.

Finally, the jump. In `player.cpp`, play the jump sound when the player jumps:

```cpp source="tmpl8-part-18/8-sound/src/player.cpp#L61-L66" {5}
```

The player already gets the game in `Tick`, for the keys, so it can reach the sounds too.

Press <kbd>F5</kbd>, and listen:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-sound/index.html" title="Alien Jump with sound effects for jumping, coins, stomping, dying and the flag, and music on the title screen and in the levels" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The game with sound effects and music. (Click the demo first, because a browser only plays sound after you click the page. Only the demo that you clicked last plays sound, so the demos on this page don't all play at once.)

</div>

:::note
The template can also build your game for the web with `build-web.bat`, but that script doesn't know about the Audio library. The web version needs a version of the library that is built for the web, and the [README of the library](https://github.com/3dgep/Audio#cmake-for-the-web-emscripten) explains how to make it. The demos in this article are built that way.
:::

## Menus

The title screen only says PRESS ENTER TO PLAY, and the game has no way to pause, or to go back to the title screen. In this section, the title screen becomes a main menu with buttons, and the game gets a pause menu, a level picker, and a screen for GAME OVER and YOU WIN!.

All these screens have the same kind of menu, a column of buttons. You choose a button with the arrow keys and <kbd>Enter</kbd>, or with the mouse. So that's a class of its own, which every scene can use.

### The Mouse

The template tells the game when the mouse moves, or when a button of the mouse goes down. In `game.hpp`, include the SDL header for the mouse:

```cpp source="tmpl8-part-18/9-menus/src/game.hpp#L1-L12" {10}
```

It has `SDL_BUTTON_LEFT`, the number of the left mouse button. Then fill in `MouseDown` and `MouseMove`:

```cpp source="tmpl8-part-18/9-menus/src/game.hpp#L23-L25" {2-3}
```

`MouseMove` remembers where the mouse is (in pixels on the screen, the template takes care of the scaling), and that it moved. `MouseDown` remembers a click of the left button. These are *events*. They can happen at any time between two frames, so the game keeps them until the next frame starts, in the same way as the keys. In `ProcessInput`, which runs before every frame, the events become the state of this frame:

```cpp source="tmpl8-part-18/9-menus/src/game.hpp#L37-L48" {9-11}
```

`clicked` and `moved` are only true in the frame after the event, just like a key in `pressed`. Then the events are cleared, ready for the next frame.

Add the functions that the scenes use, and the members for the mouse:

```cpp source="tmpl8-part-18/9-menus/src/game.hpp#L50-L70" {3-7,19-21}
```

The scenes read the mouse with `MouseX`, `MouseY`, `MouseClicked` and `MouseMoved`. `Quit` is for the QUIT button of the main menu.

In `game.cpp`, include `SDL_events.h`:

```cpp source="tmpl8-part-18/9-menus/src/game.cpp#L1-L6" {5}
```

That's the header of SDL's events, which `Quit` needs. Add `Quit` at the bottom of the file:

```cpp source="tmpl8-part-18/9-menus/src/game.cpp#L40-L46"
```

`SDL_PushEvent` puts an event in the queue of SDL, as if it came from the operating system. `SDL_EVENT_QUIT` is the event that SDL sends when you close the window, so the template ends the game in the same way.

### The Menu Class

Add a header file `menu.hpp`:

```cpp source="tmpl8-part-18/9-menus/src/menu.hpp#L1-L35"
```

A menu has a label for every button, and remembers which button is selected. `top` is the y of the first button, and the buttons are below each other, 28 pixels apart. `button.png` has two frames, a normal button and a selected one. `Tick` returns the number of the button that was chosen in this frame, or -1 when none was.

Add `menu.cpp`, with `Tick`:

```cpp source="tmpl8-part-18/9-menus/src/menu.cpp#L1-L32"
```

The down arrow selects the next button, and the up arrow the previous one. The `%` makes the selection wrap around, from the last button to the first one, and back. `selected + count - 1` instead of `selected - 1` keeps the number positive, because `%` of a negative number is negative in C++.

The mouse selects the button that it moves onto. It only does that when it moves, so the mouse doesn't take the selection away from the arrow keys when it just sits on a button. A change of selection plays a short sound.

<kbd>Enter</kbd> or <kbd>Space</kbd> chooses the selected button, and so does a click on it.

Add `Draw`:

```cpp source="tmpl8-part-18/9-menus/src/menu.cpp#L34-L43"
```

Every button is drawn in the middle of the screen, with its label on it. The selected button gets the other frame of the sprite.

And add `ItemAt`, which finds the button under the mouse:

```cpp source="tmpl8-part-18/9-menus/src/menu.cpp#L45-L54"
```

The mouse isn't on a button when it's to the left or the right of the buttons, or above the first one. Otherwise, `(y - top) / Spacing` is the number of the button, but the mouse can also be in the space between two buttons, or below the last one.

### The Main Menu

The title screen becomes the main menu. Change `menu_scene.hpp`:

```cpp source="tmpl8-part-18/9-menus/src/menu_scene.hpp#L1-L28" {3-4,11,20,23,25-26}
```

`Item` gives the buttons a name, in their order in the menu. This is a plain `enum`, not an `enum class`, because its values convert to an `int` by themselves. That's handy here, because `Menu::Tick` returns the number of the button as an `int`.

The main menu also shows a background, which slowly scrolls by. `scroll` is how far it has scrolled, and the `120` of the menu is the y of its first button, below the title.

In `menu_scene.cpp`, include `level_select_scene.hpp` (you'll write it next), and add the buttons in the constructor:

```cpp source="tmpl8-part-18/9-menus/src/menu_scene.cpp#L1-L17" {4,11-15}
```

A web page can't close itself, so the web version of the game has no QUIT button. `__EMSCRIPTEN__` is defined when the game is built for the web, and `#ifndef` (*if not defined*) leaves the line out then.

`Tick` scrolls the background, and reacts to the buttons:

```cpp source="tmpl8-part-18/9-menus/src/menu_scene.cpp#L19-L28" {3-9}
```

`scroll` goes up by 20 pixels per second, so the background slowly scrolls by, as if the camera moves through a level. The `switch` compares the number of the chosen button with the `Item` values. When no button was chosen, `menu.Tick` returns -1, which matches no `case`, and nothing happens.

`Draw` draws the background, the title and the menu, with a reminder of the keys at the bottom:

```cpp source="tmpl8-part-18/9-menus/src/menu_scene.cpp#L30-L37" {3,5-6}
```

The background gets `scroll` as the x of the camera, and a height of 0, so its strip stays at the bottom of the screen.

### The Level Picker

The LEVELS button opens a scene with a button for every level. Add `level_select_scene.hpp`:

```cpp source="tmpl8-part-18/9-menus/src/level_select_scene.hpp#L1-L25"
```

It has the same background as the main menu, but it doesn't scroll here. `panel.png` is a frame with a dark border, behind the menu.

Add `level_select_scene.cpp`, with the constructor:

```cpp source="tmpl8-part-18/9-menus/src/level_select_scene.cpp#L1-L17"
```

The buttons are made from `PlayScene::LevelCount`, so a fourth level gets a button by itself. The last button goes back to the main menu.

Add `Tick`:

```cpp source="tmpl8-part-18/9-menus/src/level_select_scene.cpp#L19-L28"
```

Button 0 is level 1, so the chosen level is `chosen + 1`. The only button after the levels is BACK.

Add `Draw`:

```cpp source="tmpl8-part-18/9-menus/src/level_select_scene.cpp#L30-L37"
```

The panel is drawn in the middle of the screen, with LEVELS at the top, and the menu on top of it.

### Game Over and You Win

At the end of the game, a scene shows a message, with buttons to play again or to go back to the main menu. Add `message_scene.hpp`:

```cpp source="tmpl8-part-18/9-menus/src/message_scene.hpp#L1-L31"
```

The scene gets the title and the message from whoever makes it, like GAME OVER and the number of coins. It keeps its own copies of them, in two `std::string`s.

Add `message_scene.cpp`, with the constructor:

```cpp source="tmpl8-part-18/9-menus/src/message_scene.cpp#L1-L15"
```

The constructor stores the title and the message in the members with the same names. In an initializer list, `title(title)` gives the member `title` the value of the parameter `title`, so they can share their name. This scene has no music, only the jingle at the end of the game, so it makes sure that no music is playing. PLAY AGAIN is the first button, so it's selected, and <kbd>Enter</kbd> plays again right away.

Add `Tick`:

```cpp source="tmpl8-part-18/9-menus/src/message_scene.cpp#L17-L24"
```

PLAY AGAIN starts a new game at level 1, and MAIN MENU goes back to the main menu.

Add `Draw`:

```cpp source="tmpl8-part-18/9-menus/src/message_scene.cpp#L26-L35"
```

The title and the message are centred on the panel, above the buttons. `Text& text` is a reference to the text of the game, so the three lines below it don't have to call `GetText` every time.

### Pause, and Starting at a Level

The play scene needs a few changes. It can start at any level (for the level picker), it can be paused, and the end of the game shows the message scene. In `play_scene.hpp`, include `menu.hpp`, and give the constructor the first level. The default value `= 1` means that `PlayScene(game)` still starts at level 1:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.hpp#L1-L29" {7,23,29}
```

`PauseItem` names the two buttons of the pause menu, like `Item` in the main menu.

Further down, add the pause menu, with a panel behind it:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.hpp#L44-L50" {4-6}
```

`paused` says whether the game is paused, and the pause menu has its first button at a y of 80.

In `play_scene.cpp`, include `message_scene.hpp`. The constructor starts at `firstLevel`, and fills the pause menu:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.cpp#L1-L16" {5,11-14}
```

`levelNumber(firstLevel)` sets the first level in the initializer list, so it's there before `StartLevel` loads the level.

In `AfterWait`, the end of the game shows the message scene, with the coins as the message:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.cpp#L43-L61" {8,15}
```

At GAME OVER, the message shows the coins that the player had when the last level started, because the coins of the level are lost with the last life.

In `Tick`, <kbd>P</kbd> pauses the game (<kbd>Escape</kbd> would be more usual, but the template closes the game with <kbd>Escape</kbd>). While the game is paused, only the pause menu works, and the rest of `Tick` is skipped, so nothing moves:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.cpp#L119-L134" {5-16}
```

The game can only be paused while the player plays, not while it waits after dying or after the flag. <kbd>P</kbd> also continues the game, just like RESUME. The `return` skips the rest of `Tick`, so the level, the player and the enemies stand still.

At the end of `Draw`, the pause menu is drawn on top of everything:

```cpp source="tmpl8-part-18/9-menus/src/play_scene.cpp#L156-L175" {14-19}
```

The game is still drawn behind the pause menu, so you can see where you were. The panel and the menu go on top of it, after the HUD.

Press <kbd>F5</kbd>. Try the buttons with the keys and with the mouse, pick a level, and pause the game with <kbd>P</kbd>:

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-menus/index.html" title="Alien Jump with a main menu, a level picker, a pause menu and GAME OVER and YOU WIN screens" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The main menu, the level picker, and the pause menu (<kbd>P</kbd>). (Click the demo first, so that it gets the keys and can play sound.)

</div>

## Settings

The last screen is the settings screen. Not every player wants the music as loud as you do, so the player can set the volume of the music and of the sound effects, and choose between a window and fullscreen. The game saves the settings in a file, so it remembers them the next time it starts.

### Saving the Settings

Add a header file `settings.hpp`:

```cpp source="tmpl8-part-18/10-settings/src/settings.hpp#L1-L15"
```

`Settings` is a `struct`, like `Body`, because it's a group of values that other code reads and changes. The values after the `=` are the defaults, for the first time the game runs.

Add `settings.cpp`, with `Load`:

```cpp source="tmpl8-part-18/10-settings/src/settings.cpp#L1-L19"
```

`Load` reads three values from `settings.txt`. `>>` reads the next value from the file into a variable, and `file >> music >> effects >> full` reads three of them in a row. A read that fails (because the file isn't there, or doesn't contain three numbers) makes the stream count as `false`, so the `if` only uses the values when all three were read. Otherwise, the defaults stay.

Below `Load`, add `Save`:

```cpp source="tmpl8-part-18/10-settings/src/settings.cpp#L21-L26"
```

`Save` writes the three values to `settings.txt`, with a space between them, like `70 100 0` (a `bool` is written as `0` or `1`). That's exactly what `Load` reads back. Opening a `std::ofstream` replaces the old file, so it only ever has the latest settings.

The file is saved in the *working directory* of the game, the folder that the game runs in. When you start the game from Visual Studio, that's the `Part 18` folder.

The game owns the settings. In `game.hpp`, include `settings.hpp`:

```cpp source="tmpl8-part-18/10-settings/src/game.hpp#L1-L8" {6}
```

Like the sounds, the settings are a member of the game, so `game.hpp` needs the whole `struct`. Then add the settings above the sounds, and `GetSettings` above `GetSounds`:

```cpp source="tmpl8-part-18/10-settings/src/game.hpp#L51-L67" {9,16}
```

`GetSettings` returns a reference, so the settings screen changes the settings of the game itself, not a copy of them.

In `game.cpp`, `Init` loads the settings, and uses them before the first scene starts:

```cpp source="tmpl8-part-18/10-settings/src/game.cpp#L13-L21" {3-7}
```

`SetFullscreen` is a function of the template. It does the same as <kbd>F11</kbd>.

### The Settings Screen

Add `settings_scene.hpp`:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.hpp#L1-L28"
```

It looks a lot like the level picker, with a background, a panel and a menu. `Item` names the four buttons, and `UpdateLabels` writes the current values on them, like MUSIC 70%.

Add `settings_scene.cpp`, starting with a helper function for the volumes:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.cpp#L1-L17"
```

A volume goes from 0% to 100% in steps of 10%, which are 11 values. `NextVolume` adds or subtracts 10, and `% 110` makes it wrap around, so after 100% comes 0%. The `+ 110` keeps the number positive when you go down from 0%, which then becomes 100%.

The constructor adds four buttons, and `UpdateLabels` gives them their text:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.cpp#L19-L24"
```

The labels start empty, because `UpdateLabels` fills them in right away, and again after every change.

`Tick` changes the setting of the selected button:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.cpp#L26-L63"
```

The left and right arrows make a value lower or higher. <kbd>Enter</kbd> or a click also makes it higher, so the mouse can change every setting too. The up and down arrows still go through the buttons, because `menu.Tick` takes care of them.

A new volume is passed on to the sounds right away, so you hear the difference. A change of the effects volume plays the sound of a coin, so you hear how loud the effects are now. BACK saves the settings, and goes back to the main menu. It only reacts to <kbd>Enter</kbd> or a click, not to the arrows.

Add `UpdateLabels`:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.cpp#L65-L72"
```

`{:>3}` in a `std::format` pattern makes the number 3 characters wide, aligned to the right, so the % sign stays in the same place for 0%, 50% and 100%.

Add `Draw`:

```cpp source="tmpl8-part-18/10-settings/src/settings_scene.cpp#L74-L81"
```

It's the same as the `Draw` of the level picker, with SETTINGS at the top.

### The Settings Button

Finally, the main menu gets a SETTINGS button. In `menu_scene.hpp`, add it to `Item`, between LEVELS and QUIT:

```cpp source="tmpl8-part-18/10-settings/src/menu_scene.hpp#L11-L20" {1,10}
```

`QuitButton` now has the number 3, so it still matches the fourth button.

In `menu_scene.cpp`, include `settings_scene.hpp`, and add the button in the same place:

```cpp source="tmpl8-part-18/10-settings/src/menu_scene.cpp#L1-L19" {6,14}
```

The order of the `Add`s has to match the order of `Item`, because `menu.Tick` returns the number of the button.

Open the settings when the button is chosen:

```cpp source="tmpl8-part-18/10-settings/src/menu_scene.cpp#L21-L31" {8}
```

That's one more `case` in the `switch`.

Press <kbd>F5</kbd>, open the settings, and change the volumes. Close the game, start it again, and the settings are still the same.

<iframe class="embed embed-tmpl8 embed-480x270" src="/demos/cpp-fast-track-18-settings/index.html" title="Alien Jump, complete, with a settings screen for the volume of the music and the sound effects, and fullscreen" loading="lazy" allowfullscreen></iframe>

<div class="caption">

The complete game, with the settings screen. (Click the demo first, so that it gets the keys and can play sound.) The web version saves the settings in the browser's memory, so it forgets them when you reload the page.

</div>

That's Alien Jump, a complete platformer with scenes, tile levels, a camera, physics, enemies, sound, menus and settings. All of it is in small classes, each in its own files, with only a few lines in `game.cpp`.

## Assignment

### Basic

1. A player who loses a life on the last level has to be careful with the ones that are left. Add a heart that the player can collect for an extra life. Use `H` for it in the level files, and frame 44 of `tiles.png` (the heart of the HUD). A heart gives a life back, but the player can have 3 lives at most. When the player already has 3 lives, the heart stays where it is. Put a heart in each level.

   :::tip[Hint]
   A heart is a lot like a coin. Look at everything that the game does for a coin (in `Level::Frame`, `Level::HitBox`, `PlayScene::TouchTiles` and `PlayScene::DrawColliders`), and do the same for the heart. Think about what should happen to a heart that the player collects, and then loses the level.
   :::

<!-- TODO: the demo of the basic assignment -->

### Intermediate

1. Add a third kind of enemy, a robot with a spike on its head (frames 15 and 16 of `characters.png`). It walks like the walker, but it can't be stomped. Jumping on it costs a life, just like touching it from the side, so the player has to jump over it. Use `S` for it in the level files, and add a few of them to the levels.

   :::tip[Hint]
   Add a value to `Enemy::Kind`. The spiked robot moves in the same way as a walker, so it can use `Walk`. `PlayScene::TouchEnemies` has to know whether an enemy can be stomped, so give `Enemy` a function that tells it.
   :::

<!-- TODO: the demo of the intermediate assignment -->

### Hard

1. Add moving platforms. A platform is a few tiles wide, and moves back and forth between two points, sideways or up and down. The player can stand on it, and moves along with it.

   :::tip[Hint]
   A platform can't be a tile, because tiles don't move. Make it a class with a `Body`, like an enemy. The player only collides with the top of a platform, so that the player can jump through it from below, which is easier to make and feels better. The player lands on a platform when it falls, and its bottom was above the top of the platform in the previous frame. While the player stands on a platform, move the player by the same distance as the platform in every frame.
   :::

<!-- TODO: the demo of the hard assignment -->

**Congratulations on getting here!** You built a complete game from a fresh template, with everything that a game needs, from the title screen to the last level. Use what you learned to make the game your own. Design new levels, add new enemies, or make a completely different game. Keep building games, because that's the best way to keep learning.
