#include "player_controller.h"

#include<godot_cpp/classes/engine.hpp>
#include<godot_cpp/classes/input.hpp>
#include<godot_cpp/classes/input_event_mouse_motion.hpp>
#include<godot_cpp/core/class_db.hpp>
#include<godot_cpp/variant/utility_functions.hpp>
#include<godot_cpp/classes/input_event_key.hpp>

using namespace godot;
 
 void PlayerController::_bind_methods(){
 
 }
 PlayerController::PlayerController(){
 }
 PlayerController::~PlayerController(){
 }
 
 void PlayerController::_ready(){
 
 if(Engine::get_singleton()->is_editor_hint()){
 return;
 }
 
 camera=get_node<Camera3D>("Camera3D");
 if(camera){
 Input::get_singleton()->set_mouse_mode(Input::MOUSE_MODE_CAPTURED);
 }
 }
 
 void PlayerController::_input(const Ref<InputEvent> &p_event){
 if(Engine::get_singleton()->is_editor_hint()){
 return;
 }
 
 Ref<InputEventKey> key_event = p_event;
	  if(key_event.is_valid() && key_event->is_pressed() && !key_event->is_echo()){
		   if(key_event->get_keycode()==KEY_P){
		  set_paused(true);
		  return;
		   }
		   if(key_event->get_keycode()==KEY_R){
			   set_paused(false);
			   return;
		   }
		   
	  }
	  
  if(!mouse_captured){
		  return;
	  }

 Ref<InputEventMouseMotion> mouse_event=p_event;
 if(mouse_event.is_valid() && camera){
 rotate_y(-mouse_event->get_relative().x * mouse_sensitivity);
 camera->rotate_x(-mouse_event->get_relative().y * mouse_sensitivity);
 
  Vector3 cam_rot = camera->get_rotation();
        cam_rot.x = Math::clamp(cam_rot.x, -1.5f, 1.5f);
        camera->set_rotation(cam_rot);
		
}

 
	  
	 
}

void PlayerController::_physics_process(double delta){

if(Engine::get_singleton()->is_editor_hint()){
return;
}

Vector3 velocity= get_velocity();
 
 if(!is_on_floor()){
 velocity.y -= gravity*static_cast<float>(delta);
 }
 
 Input *input = Input::get_singleton();
 
 Vector2 input_dir = Vector2(0,0);
 
 if (input->is_key_pressed(KEY_D)) input_dir.x += 1;
 if (input->is_key_pressed(KEY_A)) input_dir.x -= 1;
 if (input->is_key_pressed(KEY_S)) input_dir.y += 1;
 if (input->is_key_pressed(KEY_W)) input_dir.y -= 1;
 
 
 
 if(input_dir.length()>0){
 input_dir=input_dir.normalized();
 }
  Vector3 direction = (get_transform().basis.xform(Vector3(input_dir.x,0,input_dir.y))).normalized();
  
  if(direction.length()>0){
  velocity.x = direction.x * move_speed;
  velocity.z = direction.z * move_speed;
  }
  
  else{
  velocity.x = Math::move_toward(velocity.x,0.0f,move_speed);
  velocity.z = Math::move_toward(velocity.z,0.0f,move_speed);
  }
  
  
  if(input->is_key_pressed(KEY_SPACE)){
	 if(is_on_floor()){
		 velocity.y=jump_velocity;
	 }
 }
  
  
  set_velocity(velocity);
  move_and_slide();
  }
  
  void PlayerController::set_paused(bool p_paused){
	  is_paused=p_paused;
	  mouse_captured=!p_paused;
	  
	  Input *input=Input::get_singleton();
	  input->set_mouse_mode(mouse_captured? Input::MOUSE_MODE_CAPTURED : Input::MOUSE_MODE_VISIBLE);
  }
	 
	 