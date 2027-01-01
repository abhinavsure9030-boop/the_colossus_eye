#pragma once

#include<godot_cpp/classes/node3d.hpp>
#include<godot_cpp/core/class_db.hpp>

using namespace godot;

class DollEntity : public Node3D {
GDCLASS(DollEntity,Node3D)

public:
 enum state{
 STATE_IDLE=0,
 STATE_FOLLOW
 };
 
 private:
 state current_state=STATE_FOLLOW;
 
 float approach_distance= 5.90f;
 float doll_speed = 8.90f;
 
 NodePath player_path;
 Node3D *player = nullptr;
 void resolve_player();
 void follow_player(double delta);
 
 
 protected:
 static void _bind_methods();
 
 public:
 void _physics_process(double delta) override;
 void _ready() override;
 
 void set_player_path(const NodePath &p_path);
 NodePath get_player_path() const;
 
 void set_doll_speed(float p_speed);
 float get_doll_speed() const;
 
 
 
 void set_approach_distance(float p_approach);
 float get_approach_distance() const;
 };