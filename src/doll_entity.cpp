#include "doll_entity.h"

#include<godot_cpp/classes/node3d.hpp>
#include<godot_cpp/variant/node_path.hpp>
#include<godot_cpp/core/math.hpp>

void DollEntity :: _bind_methods(){
 ClassDB :: bind_method(D_METHOD("set_player_path","p_path"), &DollEntity :: set_player_path);
 ClassDB :: bind_method(D_METHOD("get_player_path"), &DollEntity :: get_player_path);
 ADD_PROPERTY(PropertyInfo(Variant :: NODE_PATH, "player_path"), "set_player_path","get_player_path");
 
 ClassDB :: bind_method(D_METHOD("get_doll_speed"), &DollEntity :: get_doll_speed);
 ClassDB :: bind_method(D_METHOD("set_doll_speed","p_speed"), &DollEntity :: set_doll_speed);
 ADD_PROPERTY(PropertyInfo(Variant:: FLOAT,"doll_speed"),"set_doll_speed","get_doll_speed");
 
 
 
 	ClassDB::bind_method(D_METHOD("set_approach_distance", "p_dist"), &DollEntity::set_approach_distance);
	ClassDB::bind_method(D_METHOD("get_approach_distance"), &DollEntity::get_approach_distance);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "Approach_Distance"), "set_approach_distance", "get_approach_distance");
 }
 
 void DollEntity :: resolve_player(){
 player= player_path.is_empty() ? nullptr : Object:: cast_to<Node3D>(get_node_or_null(player_path));
 }
 
 void DollEntity :: _ready(){
 resolve_player();
 }
 
 void DollEntity :: _physics_process(double delta){
 if(player==nullptr){
 resolve_player();
 
 if(player==nullptr){
 return;
 }
 }
 
 switch(current_state){
 case STATE_IDLE:
 break;
 
 case STATE_FOLLOW:
 follow_player(delta);
 break;
 }
 }
 
 void DollEntity :: follow_player(double delta) {
  Vector3 doll_pos = get_global_position();
  Vector3 player_pos = player -> get_global_position();
  
  Vector3 look_target = Vector3(player_pos.x,player_pos.y,player_pos.z);
  
  if(doll_pos.distance_squared_to(look_target)>0.0001f){
      look_at(look_target,Vector3(0.0f,1.0f,0.0f));
	 }
  Vector3 to_player = player_pos - doll_pos;
  to_player.y = 0.0f;
  float dist = to_player.length();
  
  if(dist < 0.001f){
return;
}
  Vector3 dir = to_player/dist;
  Vector3 target = player_pos - dir* approach_distance;
  target.y = player_pos.y;
  
  float step = doll_speed*static_cast<float>(delta);
  Vector3 next_pos = doll_pos.move_toward(target,step);
  next_pos.y = doll_pos.y;
  set_global_position(next_pos);
  
  }
  
  void DollEntity :: set_player_path(const NodePath &p_path) {
  player_path = p_path;
  if(is_inside_tree()) {
  resolve_player();
  }
  }
   NodePath DollEntity :: get_player_path() const { return player_path; }
   
   void DollEntity :: set_doll_speed(float p_speed) {
   
 doll_speed = Math::max(0.0f,p_speed);
 }
  
  float DollEntity :: get_doll_speed() const { return doll_speed; }
  
  void DollEntity :: set_approach_distance(float p_approach) {
  approach_distance = Math :: max(0.0f,p_approach);
  }
   float DollEntity :: get_approach_distance() const { return approach_distance; }
   
 
 