package kicker

datatype Point {
	x: int
	y: int
	pos: int
}

datatype WorldModel {
	gameMode: string
	kickable: boolean
	ball: Point
	goalCenter: Point
	inGoalCenter : boolean
	catchable : boolean
	isInOurPenaltyArea : boolean
	tackleProbability : real
	goalPosition : Point
	playerType: int
	cyclesToGoalieReachBall : int
	cyclesToOpponentReachBall : int
}

datatype PlayerAgent { worldModel : server::WorldModel goalie : boolean }

interface MovementI {
	doMove( agent : PlayerAgent )
	doDribble ( )
}

interface ShootI {
	doShoot()
}

stm KickerStm {
	var wm : WorldModel
	var canShoot : boolean
	var kickable : boolean
	var agent : PlayerAgent
	input context {  uses server::UpdateWorldModelKickerI }
	output context { requires ShootI requires MovementI }
	cycleDef cycle == 1
	initial i0
	final f0

	state SGoToBall {
		entry kickable = isKickable()
	}

	junction j0
	state SShoot {
		entry canShoot = canShootToGoal ( )
	}

	state SDribble {
		entry $ doDribble ( )
	}

	junction j2
	junction j1
	junction j3

	transition t4 {
		from j0
		to SShoot
	condition kickable
	}
	transition t9 {
		from SDribble
		to j1
	}
	transition t1 {
		from SGoToBall
		to j0
	}
transition t2 {
		from j2
		to SDribble
		condition not canShoot
	}
	transition t5 {
		from SShoot
		to j2
	}
	transition t8 {
		from j3
		to SGoToBall
		condition isPlayOn(agent)
	}
	transition t10 {
		from j3
		to f0
		condition not isPlayOn(agent)
	}
transition t3 {
		from j0
		to j1
		condition 
	
		not kickable
		action $ doMove (agent)
	}
transition t6 {
		from j2
		to j1
		condition canShoot
		action $ doShoot ( )
	}
transition t0 {
		from i0
		to j3
	}
	transition t7 {
		from j1
		to f0
	}
}

function isKickable() : boolean {}

function canShootToGoal(): boolean { }

function isPlayOn(agent: PlayerAgent): boolean {}
 