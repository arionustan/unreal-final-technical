# Finals. Technical Task

Unreal for Software Engineers, Fall 2026 (KBTU GameLab). Unreal Engine 5.6, Blueprints on the Third Person template.

**Video:** `Video/TechnicalTask.mp4`

## How it works

1. Stepping on the button opens the container and four cubes fall out.
2. The player collects the cubes. The counter on screen shows how many are carried.
3. Pressing E at a slot places one cube. A filled slot does not accept a second one.
4. When all four slots are filled, the platform turns green. Stepping on it lifts the player.
5. The YOU WIN screen appears with a Restart button that reloads the level.

## Blueprints (`Content/BP`)

`BP_Button`, `BP_Container`, `BP_Cube`, `BP_Slot`, `BP_Platform`, `BP_WinHUD`

## How to open

Open `FinalTech.uproject` in Unreal Engine 5.6, agree to rebuild the module if asked, then press Play.

Made with help from Claude (AI assistant).
