#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/variant/vector2i.hpp>

namespace godot {

class GameLogic : public Node {
    GDCLASS(GameLogic, Node)

    TileMapLayer *terrain = nullptr;
    TileMapLayer *buildings = nullptr;
    TileMapLayer *triggers = nullptr;
    TileMapLayer *objects = nullptr;
    TileMapLayer *creatures = nullptr;

    Vector2i player_tile = Vector2i(2, 2);

protected:
    static void _bind_methods();

public:
    GameLogic();
    ~GameLogic();

    void set_layers(TileMapLayer *p_terrain, TileMapLayer *p_buildings,
            TileMapLayer *p_triggers, TileMapLayer *p_objects, TileMapLayer *p_creatures);

    void set_player_tile(const Vector2i &p_tile);
    Vector2i get_player_tile() const;

    // 嘗試往 dir 方向走一格。回傳實際抵達的 tile（撞牆則不變）。
    // 若踩到觸發格會發 "trigger_entered" signal。
    Vector2i try_move(const Vector2i &p_dir);

    bool is_blocked(const Vector2i &p_tile) const;
};

}
