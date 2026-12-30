#ifndef PLAYER_CONTROLLER_H
#define PLAYER_CONTROLLER_H
#include<godot_cpp/classes/character_body3d.hpp>
#include<godot_cpp/classes/input_event.hpp>
#include<godot_cpp/classes/camera3d.hpp>
 namespace godot{
	 
	 class PlayerController : public CharacterBody3D{
		 GDCLASS(PlayerController,CharacterBody3D)
		 
		 private: 
		    float move_speed=5.18f;
			float jump_velocity=6.03f;
			float mouse_sensitivity=0.008f;
			float gravity=9.8f;
			bool mouse_captured=true;
			bool is_paused=false;
			Camera3D *camera=nullptr;
			
			void set_paused(bool p_paused);
		
		protected:
		    static void _bind_methods();
			
		public:
		    PlayerController();
			~PlayerController();
			
			void _ready() override;
			void _input(const Ref<InputEvent> &p_event) override;
			void _physics_process(double delta) override;
	 };
 }
 
 #endif