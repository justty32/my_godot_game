using Godot;

public partial class Player : Node2D
{
    [Export] public int TileSize = 32;

    // 是否播放移動補間動畫。關閉 = 瞬間移動到下一格（勇者鬥惡龍1風格）
    [Export] public bool UseMoveAnimation = true;

    // 移動一格所需秒數。越小越快。例如 0.08 很快、0.3 很慢
    [Export(PropertyHint.Range, "0.01,1.0,0.01")]
    public float MoveDuration = 0.18f;

    private bool _moving = false;

    public override void _Process(double delta)
    {
        if (_moving) return;

        Vector2I dir = Vector2I.Zero;
        if (Input.IsActionPressed("ui_right")) dir = Vector2I.Right;
        else if (Input.IsActionPressed("ui_left")) dir = Vector2I.Left;
        else if (Input.IsActionPressed("ui_down")) dir = Vector2I.Down;
        else if (Input.IsActionPressed("ui_up")) dir = Vector2I.Up;

        if (dir != Vector2I.Zero)
            StartMove(dir);
    }

    private void StartMove(Vector2I dir)
    {
        var target = Position + new Vector2(dir.X, dir.Y) * TileSize;

        if (!UseMoveAnimation)
        {
            Position = target;
            return;
        }

        _moving = true;
        var tween = CreateTween();
        tween.TweenProperty(this, "position", target, MoveDuration);
        tween.TweenCallback(Callable.From(() => _moving = false));
    }
}
