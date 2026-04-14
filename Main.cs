using Godot;

public partial class Main : Node2D
{
    public override void _Ready()
    {
        var ground = GetNode<TileMapLayer>("Ground");
        var walls = GetNode<TileMapLayer>("Walls");

        for (int x = 0; x < 20; x++)
            for (int y = 0; y < 15; y++)
                ground.SetCell(new Vector2I(x, y), 0, new Vector2I(0, 0));

        for (int x = 0; x < 20; x++)
        {
            walls.SetCell(new Vector2I(x, 0), 0, new Vector2I(1, 0));
            walls.SetCell(new Vector2I(x, 14), 0, new Vector2I(1, 0));
        }
        for (int y = 0; y < 15; y++)
        {
            walls.SetCell(new Vector2I(0, y), 0, new Vector2I(1, 0));
            walls.SetCell(new Vector2I(19, y), 0, new Vector2I(1, 0));
        }
    }
}
