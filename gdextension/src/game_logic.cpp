#include "game_logic.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void GameLogic::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_layers", "terrain", "buildings", "triggers", "objects", "creatures"),
            &GameLogic::set_layers);
    ClassDB::bind_method(D_METHOD("set_player_tile", "tile"), &GameLogic::set_player_tile);
    ClassDB::bind_method(D_METHOD("get_player_tile"), &GameLogic::get_player_tile);
    ClassDB::bind_method(D_METHOD("try_move", "dir"), &GameLogic::try_move);
    ClassDB::bind_method(D_METHOD("is_blocked", "tile"), &GameLogic::is_blocked);

    ADD_SIGNAL(MethodInfo("trigger_entered", PropertyInfo(Variant::VECTOR2I, "tile")));
    ADD_SIGNAL(MethodInfo("move_blocked", PropertyInfo(Variant::VECTOR2I, "tile")));
}

GameLogic::GameLogic() {}
GameLogic::~GameLogic() {}

void GameLogic::set_layers(TileMapLayer *p_terrain, TileMapLayer *p_buildings,
        TileMapLayer *p_triggers, TileMapLayer *p_objects, TileMapLayer *p_creatures) {
    terrain = p_terrain;
    buildings = p_buildings;
    triggers = p_triggers;
    objects = p_objects;
    creatures = p_creatures;
}

void GameLogic::set_player_tile(const Vector2i &p_tile) { player_tile = p_tile; }
Vector2i GameLogic::get_player_tile() const { return player_tile; }

static inline bool has_cell(TileMapLayer *layer, const Vector2i &tile) {
    return layer != nullptr && layer->get_cell_source_id(tile) != -1;
}

bool GameLogic::is_blocked(const Vector2i &p_tile) const {
    // 地形若為空（無 cell）視為不可走
    if (terrain != nullptr && terrain->get_cell_source_id(p_tile) == -1) return true;
    if (has_cell(buildings, p_tile)) return true;
    if (has_cell(objects, p_tile)) return true;
    if (has_cell(creatures, p_tile)) return true;
    return false;
}

Vector2i GameLogic::try_move(const Vector2i &p_dir) {
    Vector2i target = player_tile + p_dir;
    if (is_blocked(target)) {
        emit_signal("move_blocked", target);
        return player_tile;
    }
    player_tile = target;
    if (has_cell(triggers, target)) {
        emit_signal("trigger_entered", target);
    }
    return player_tile;
}
