# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 專案概述

Dragon Quest 風格的 2D 格子制日式 RPG，用 Godot 4.3 + C# (godot-mono)。
**核心設計決定：實際遊戲邏輯以 GDExtension (C++) 實作，C# 端只負責節點綁定、輸入、動畫；觸發事件一律呼叫 GDExtension。**

## 架構

### 分層
- **C# (表層)** — `Player.cs`, `Main.cs`：讀輸入、播放 tween 動畫、呼叫 GDExtension
- **GDExtension (邏輯核心)** — `gdextension/src/`：移動驗證、碰撞、觸發事件

### 地圖五層抽象（C++ interface，使用者會自行用 GDExtension 繼承實作）
位於 `gdextension/src/interfaces/`（進行中，只寫好 `map_layer.h` 基類）：
1. **Terrain 地形** — `is_walkable(tile)`；地形不存在視為不可走
2. **Buildings 建築** — 有 cell 即阻擋
3. **Triggers 觸發區域** — 踩到發 signal
4. **Objects 物件** — 有 cell 即阻擋
5. **Creatures 生物** — 有 cell 即阻擋（之後可能改真 Node）

基類 `MapLayer : Node` 有 `has_at(tile)` / `blocks_at(tile)` 兩個虛擬方法。還需建立五個語意子介面檔案：`terrain_layer.h`, `building_layer.h`, `trigger_layer.h`, `object_layer.h`, `creature_layer.h`。

### GameLogic（C++）
`gdextension/src/game_logic.{h,cpp}` — 目前實作直接持有 `TileMapLayer*`，**待重構**改為持有上述五個 interface 指標。暴露：
- `try_move(dir) -> Vector2i`：回傳實際抵達 tile，撞牆則不動
- `is_blocked(tile) -> bool`
- signals：`trigger_entered(tile)`, `move_blocked(tile)`

### Player.cs 流程
讀方向鍵 → 呼叫 `GameLogic.try_move(dir)` → 若 tile 有變化，tween 移動 sprite 到新位置。
Exports：`UseMoveAnimation`（布林，關閉=瞬移）、`MoveDuration`（每格秒數 0.01–1.0）。
**目前 Player.cs 尚未接上 GameLogic，還在 C# 端算位移，需改寫。**

## 常用指令

```bash
# 建 GDExtension（需先在 gdextension/ 下 clone godot-cpp 為 submodule）
cd gdextension && scons platform=linux target=template_debug

# 執行（在 Godot 編輯器開 project.godot，按 F5；或）
godot --path .
```

專案根還需一個 `game.gdextension` 檔指向編譯出的 `bin/libgame.*`（**尚未建立**）。

## 待辦（下次接續）
1. 建立五個語意 interface 子類別頭檔（繼承 `MapLayer`）
2. 把 `game_logic.{h,cpp}` 改為使用 interface 指標而非 `TileMapLayer*`
3. 在 `register_types.cpp` 用 `GDREGISTER_ABSTRACT_CLASS` 註冊所有 interface
4. 建立 `game.gdextension` 檔
5. 把 `Player.cs` 改為呼叫 `GameLogic.try_move` 並用回傳 tile 計算動畫目標位置
6. `Main.cs` / `Main.tscn` 重新規劃五層節點結構，移除目前直接操作 `TileMapLayer` 的臨時程式碼

## 素材
- `tileset.png` (64×32, 兩格：草地/牆)、`player.png` (32×32) — Python/PIL 程式生成的佔位圖
- `tileset.tres` — TileSet 資源，32×32 tile，atlas source 0
- 圖塊大小統一 32×32；viewport 640×480（20×15 格）
