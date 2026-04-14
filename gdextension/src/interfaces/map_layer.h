#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/vector2i.hpp>

namespace godot {

// 所有地圖層的共通基底。不要直接使用，繼承下面五種語意界面之一。
class MapLayer : public Node {
    GDCLASS(MapLayer, Node)
protected:
    static void _bind_methods() {}
public:
    // 此 tile 是否存在任何內容（視覺或邏輯上）
    virtual bool has_at(const Vector2i &tile) const { return false; }
    // 此 tile 是否阻擋移動
    virtual bool blocks_at(const Vector2i &tile) const { return false; }
};

}
