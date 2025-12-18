#include <typeinfo>
#include "rcsc/geom/vector_2d.h"
#include <boost/statechart/custom_reaction.hpp>
#include <boost/statechart/termination.hpp>

#include <boost/statechart/event.hpp>
#include <boost/statechart/result.hpp>
#include <boost/statechart/simple_state.hpp>
#include <boost/statechart/state.hpp>
#include <boost/statechart/state_machine.hpp>
#include <boost/statechart/transition.hpp>
#include <rcsc/player/soccer_action.h>
#include <rcsc/player/world_model.h>
#include <rcsc/player/player_agent.h>

namespace sc = boost::statechart;
using namespace rcsc;

/* =============== Interfaces Translation =============== */
void doMove(PlayerAgent*  agent);
void doDribble();
void doShoot();

/* =============== Functions Translation =============== */



/* =============== State Machines Translation =============== */
class KICKER_KICKERSTM_Robosim : rcsc::SoccerBehavior {
public:
	struct KickerStm_i;
	struct KickerStm : sc::state_machine<KickerStm, KickerStm_i>{};
	bool execute(rcsc::PlayerAgent* agent) override;
	struct Transition : sc::event<Transition> {};
	// Variable declaration
	static const WorldModel&  wm;
	static bool canShoot;
	static bool kickable;
	static PlayerAgent*  agent;
	// Functions signatures
	static bool isKickable();
	static bool canShootToGoal();
	static bool isPlayOn(PlayerAgent*  agent);
	/*Node functions.*/
	/* Initial Node from state machine.*/
	struct i0 : sc::state < i0, KickerStm > {
		
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
				return transit<j3>();
		}
	};
	
	/* Final Node from state machine.*/
	struct f0 : sc::simple_state < f0, KickerStm > {
		
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
				return terminate();
		}
	};
	
		struct SGoToBall : sc::state < SGoToBall, KickerStm > {
	SGoToBall(my_context ctx) : my_base(ctx) {
		kickable = isKickable();
	};
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j0>();
		}
	};
	
	struct j0 : sc::simple_state < j0, KickerStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if(kickable) {
				return transit<SShoot>();
			}
			else if(!kickable) {
				return transit<j1>();
			}
		}
	};
	
		struct SShoot : sc::state < SShoot, KickerStm > {
	SShoot(my_context ctx) : my_base(ctx) {
		canShoot = canShootToGoal();
	};
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j2>();
		}
	};
	
		struct SDribble : sc::state < SDribble, KickerStm > {
	SDribble(my_context ctx) : my_base(ctx) {
		doDribble();
	};
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j1>();
		}
	};
	
	struct j2 : sc::simple_state < j2, KickerStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if(!canShoot) {
				return transit<SDribble>();
			}
			else if(canShoot) {
				return transit<j1>();
			}
		}
	};
	
	struct j1 : sc::simple_state < j1, KickerStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<f0>();
		}
	};
	
	struct j3 : sc::simple_state < j3, KickerStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if(isPlayOn(agent)) {
				return transit<SGoToBall>();
			}
			else if(!isPlayOn(agent)) {
				return transit<f0>();
			}
		}
	};
	
};

/* =============== Software Operation Translation =============== */
