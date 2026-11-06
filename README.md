<div align="center">
<h1>MHP</h1>
<p align="center">
   <img alt="logo" src="https://github.com/user-attachments/assets/a7041ec4-6ad2-40d0-88c1-597ea2ffac36" />
</p>
</div>
 
<hr/>



# Intro

As is typically the case with R* titles, due to their initial development for PS2, combined with limited time and resources for porting to a completely different architecture, their PC ports often suffer from visual degradation, quality and feature loss.

MHPatches is a plugin that aims to restore some PS2 graphics and features lost during porting, while also implementing essential fixes and improvements for the PC version of Manhunt.




# Installation

* Download the archive from [Releases section](https://github.com/Fire-Head/MHP/releases)
* Extract `MHP.asi`, `MHP.ini` and `MHP` folder into your Manhunt root or `scripts/` directory

> [!IMPORTANT]
> [UAL](https://github.com/ThirteenAG/Ultimate-ASI-Loader) is required to run the mod!

> [!IMPORTANT]
> Since Microsoft has broken compatibility with DirectX 8 in recent versions of Windows, you need to install a translation layer to map d3d8 to a newer API!

> [!NOTE]
> [debugmenu.dll](https://github.com/Fire-Head/debugmenu_mh) is recommended to be installed!



# PS2 Alpha Test

Pixel Test stage in PS2's GS differs significantly from what PC/Xbox had at the time and provides more control over Depth and Alpha Test,
which made it possible for developers to implement more efficient and higher-quality rendering.

Criterion took advantage of this when creating graphics pipelines for their engine, and since they couldn't provide full parity across all platforms,
they focused on performance and quality on each platform individually, and on PS2 in particular.

This became a problem for R*, as they constantly had to deal with alpha channel issues in the PC/Xbox ports of their games,
and implement various hacks and tweak assets in an attempt to fix it, which, however, didn't work very well in practice.

The plugin replicates [SkyGFX's](http://gta.rockstarvision.com/skygfx/skygfx.html#PS2atest) approach to mimic the PS2's Alpha Test behaviour and also disables R*'s rendering hacks if this option is enabled.

<table>
  <th>
    <img width="1280" height="1024" alt="alphatest_pcxbox" src="https://github.com/user-attachments/assets/263013fc-2979-4234-ac4c-41a6c06d33bb" />
  </th>
  <th>
    <img width="1280" height="1024" alt="alphatest_ps2" src="https://github.com/user-attachments/assets/cef6506a-8fe1-4c32-82db-6643de147c15" />
  </th>
</table>

> [!NOTE]
> To achieve perfect PS2 matching some PS2 assets (dffs/txds) must be installed!



# PS2 Halos

The game on PS2 has an additional animated 3D wireframe sphere around collectible pickups, which is missing on other platforms due to certain circumstances.

The reason is that the developers forgot to disable the corona texture after it was rendered, which results in this texture being applied to the 3D sphere, causing it to blend with the previous layer and practically become invisible.
This bug is present on all platforms, but on PS2, due to differences in RenderWare's rendering pipeline implementation, this texture turns off automatically, preventing the bug from occurring on this platform.

The plugin solves this by fixing the bug directly, which completely simulates PS2 behaviour, but in a more correct way.

<img width="800" height="640" alt="halo" src="https://github.com/user-attachments/assets/30b68239-c2cb-412d-95ac-a6334cc6ff4d" />



# Usable objects highlighting fix

On PS2/Xbox, in some parts of the playthrough, the game guides the player by highlighting an object they need to interact with.

This feature was accidentally broken on PC due to overly aggressive compiler optimisation of floating-point operations, which caused the code that calculated the brightness of objects to break.

The fix restores the original behaviour by porting the PS2 code back.


<img width="625" height="477" alt="Usableobject" src="https://github.com/user-attachments/assets/10888945-bba7-4a10-9137-ff3a642da050" />



# Crosshair Fix

Due to differences between PC and connsole controls, the developers added a dot crosshair to the port, but unfortunately they left it enabled when the sniper rifle / Tranquiliser scope is active, resulting in two crosshairs being displayed simultaneously.

This fix resolves the issue by turning it off when the scope is active.

<img width="800" height="640" alt="crosshairfix" src="https://github.com/user-attachments/assets/b7448cf8-09f2-4316-9578-c4822c816a3f" />



# Skin Fallback Fix

The game supports randomised skin textures for a single character model, which helps to achieve variety in look of hunters without wasting extra resources on unique meshes.

However, due to a flaw in the implementation of this feature, as soon as randomisation is used at least once, the game will "forget" the default skin texture for the character without randomisation, causing it to change dynamically during gameplay.

Although this is a serious issue, [Cerberus Soldiers/Cerberus Leader](https://www.youtube.com/watch?v=9eA-QAMVXtY) is the only known case where it occurs.

The fix sets the default texture to the model if no randomisation is used.



# PS2 MatFX DualPass and EnvMap

MatFX is a RenderWare plugin that provides a set of graphics pipelines to achieve some material effects.
Due to differences in architecture, Criterion implemented them individually, causing the same effect to look slightly different across certain platforms.

In the case of Manhunt, only two are used, and MHP provides options to enable the closest PS2 equivalents for them.

* ### Dual-Pass Texture Mapping
  This effect works by combining the primary texture with a second texture.
  
  Used exclusively for [Player Damage](#ps2-player-damage) in the game.
  
  The plugin provides an option to replace this pipeline with a new one implemented using shaders that replicate PS2 blending as accurately as possible. 

  <table>
    <th>
      <img width="1280" height="1024" alt="matfxdualpass_pcxbox" src="https://github.com/user-attachments/assets/bb629ca3-4144-49c6-bd40-dd6d27028710" />
    </th>
    <th>
      <img width="1280" height="1024" alt="matfxdualpass_ps2" src="https://github.com/user-attachments/assets/b7ddb47b-cd25-44f4-9999-cc3ae498248d" />
    </th>
  </table>

* ### Environment Mapping
  This effect creates the illusion of a reflective surface by mapping an environment texture.
  
  Used for vehicles that are placed on some levels.
  
  The plugin provides an option to replace this pipeline with the one from [SkyGFX](http://gta.rockstarvision.com/skygfx/skygfx.html#VCvehicle), which simulates PS2 behaviour.

> [!NOTE]
> It's recommended to use PS2 EnvMap only if you are using assets from PS2 version, since PC assets are adapted to look good with the original PC environment-mapping pipeline.
  


# PS2 Player Damage

The game features additional visual effects for characters by utilising a second set of UV coordinates to blend an overlay texture with the primary one using multitexturing.

On PS2, this was implemented using an old trick with [palette swapping](https://en.wikipedia.org/wiki/Palette_swap), that allowed the alpha channel of several segments of the texture to be changed independently with no performance cost, as a result the game features a smooth appearance of bruises and bloodstains depending on the player's health stats, as well as separate sweat stains that appear when sprinting.

<img width="128" height="128" alt="dmgps2" src="https://github.com/user-attachments/assets/f2b0ae46-56dc-4ad9-ad22-802e8e9dbbd0" />


On PC, since GPUs of that time had already dropped hardware palette support, the developers had to heavily simplify this feature, implementing it by simply swapping premade textures, which they added to the game's assets.
Unfortunately, to fully implement the feature as it was on PS2, this approach would have required adding far too many variations of these textures, so they had to limit themselves to an absolute minimum of 8 textures.
As a result, the port lost not only the smooth transition of these effects but also the logic behind the appearance of sweat stains.

<img width="1024" height="128" alt="pc" src="https://github.com/user-attachments/assets/77f18ee3-ea02-43eb-beb8-47fe3e85f686" />


The plugin restores the original PS2 behaviour by offloading palette processing to CPU-side and rebuilding textures only when they are updated,
Which is, of course, a slower in terms of performance, but given the low texture resolution, low palette update rate, and small number of characters on screen, it doesn't change much even for CPUs of the era when the game was released.

<img width="632" height="474" alt="playerdamage" src="https://github.com/user-attachments/assets/ec57a56d-8ed5-477d-9f80-1f4e94c9ba02" />

> [!NOTE]
> It's recommended to use this in combination with [PS2's DualPass MatFX](#dual-pass-texture-mapping), since this feature was designed with it in mind.



# Lighting Fixes

With PS2's Vector Units (VU0 and VU1), developers could implement their own programmable, hardware-accelerated lighting algorithms using custom microcode.
This provided significant flexibility in designing rendering pipelines, even before programmable vertex shaders became available on PC GPUs.

On PCs of that era, hardware-accelerated lighting was provided by fixed-function [T&L](https://en.wikipedia.org/wiki/Transform,_clipping,_and_lighting) pipelines.
Although this resulted in a significant increase in performance, it imposed limitations on developers ability to control lighting calculations.

These differences heavily impacted RenderWare, bringing distinct pros and cons for each platform, and though PC GPUs with shader support were already available at the time of the game's release and could overcome these differences,
Criterion's engine still uses fixed-function pipelines to stay compatibile with older hardware, which resulted in the following issues because the game was primarily designed for PS2:

* ### Vertex Alpha
  Due to the limitations of fixed-state rendering, some objects that use vertex transparency with lighting enabled suffer from rendering issues.
  
  <table>
    <th>
      <img width="1280" height="1024" alt="vertexalpha_pcxbox" src="https://github.com/user-attachments/assets/2336c584-4458-4330-8189-c74857b345fd" />
    </th>
    <th>
      <img width="1280" height="1024" alt="vertexalpha_ps2" src="https://github.com/user-attachments/assets/6497e5d6-5501-462a-b171-4afd4e56ef97" />
    </th>
  </table>

* ### T&L
  Due to differences in the [T&L](https://en.wikipedia.org/wiki/Transform,_clipping,_and_lighting) implementation on NVIDIA cards, spotlights are brighter than they should be.
  
  <img width="1280" height="1024" alt="lighting" src="https://github.com/user-attachments/assets/e08ec639-a2c9-4f3b-90ec-debf08889414" />


The plugin solves both issues by porting the default rendering pipeline from fixed-state to DirectX 8.1 shaders, while using ATI's lighting formula, which ultimately produces a result identical to PS2 and still remains compatible with some older hardware.



# PS2 Brightness

For the PC port, R* changed the way brightness settings work, and in addition to the ambient light brightness level, this option now also controls the screen gamma level. As a result, the game may look 'washed out' at high values.

This feature restores the brightness behaviour to the PS2 state.

<img width="1920" height="960" alt="Brightness" src="https://github.com/user-attachments/assets/f7818842-87ad-42e5-b775-39d03bba6d72" />

> [!NOTE]
> Since PC and PS2 brightness ranges aren't compatible, you may need to adjust it again in the settings menu!



# PS2 CameraFX

On PS2, the game has a permanent stylistic filter that adjusts colours and adds some blur. 

For PC/Xbox, the developers decided to keep it only for scripted scenes and additionally made it optional via the menu.

This option restores the filter during gameplay as it was on PS2, and also adds support for higher resolutions to it.

<img width="1280" height="1024" alt="camerafx" src="https://github.com/user-attachments/assets/c3abcda4-ae1c-4cb5-891c-ec833a0206fb" />



# YCbCr

The component video output was the most common option for 6th-generation consoles to achieve the highest-quality picture.
But due to the specifics of its video signal transmission, it transforms the image into the YCbCr colour space, and this creates a slight deviation from the original RGB source, which, in some cases, makes certain games from this generation look better.

The plugin adds an option that replicates this by implementing its own filter, which converts colours to YCbCr space and back to RGB, thereby simulating component signal colours.


<img width="1280" height="1024" alt="YCbCr" src="https://github.com/user-attachments/assets/7b165acb-8a5a-47e0-a57b-e8ac25d8ad21" />



# Rain
Manhunt borrowed the rain code from GTA along with the weather system, and although it was stylistically adapted, it also was significantly downgraded to improve performance.

The plugin adds an option that restores the density and proper logic of the rain by using some GTA III code, while keeping the stylised part unchanged.



# MSAA and MSAA RW support

The plugin adds an option to control the [multisample anti-aliasing](https://en.wikipedia.org/wiki/Multisample_anti-aliasing) level and restricts its application strictly to 3D elements, which prevents things like HUD and menus from rendering incorrectly.

The plugin also adds an optional MSAA support to the game engine, which fixes the black screen issues specific to NVIDIA GPUs.

> [!NOTE]
> (For ATI GPUs users!) Thanks to the driver developers, MSAA RW support option is unnecessary and can be left disabled for an extra performance boost.



# Anisotropy
The plugin adds an option to control the [anisotropic filtering](https://en.wikipedia.org/wiki/Anisotropic_filtering) level.

> [!NOTE]
> Textures in the PC port don't have mip-maps, so you'll have to generate them yourself for this option to work.



# Display

The video mode has received improvements and QoL changes such as windowed/borderless mode with multi-monitor support or proper cursor lock.
Besides, any windowed mode now can be placed and sized manually in the config.

<img width="1920" height="1080" alt="windowed" src="https://github.com/user-attachments/assets/c93ab0ef-9756-4b14-b108-37881862e067" />



# Special Thanks
* aap - for providing his PS2 EnvMap pipeline and helping with PS2 RenderWare research.
* ermaccer - for making [video](https://www.youtube.com/watch?v=C8XR1K14h8A) about the plugin.
