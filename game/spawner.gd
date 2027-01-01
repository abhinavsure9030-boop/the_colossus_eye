extends Marker3D
@export var spawn_delay:float=5
@export var doll_spawn:PackedScene


func _ready() -> void:
	await get_tree().create_timer(spawn_delay).timeout
	var doll = doll_spawn.instantiate()
	get_parent().add_child(doll)
	doll.global_position = global_position


func _process(_delta: float) -> void:
	pass
