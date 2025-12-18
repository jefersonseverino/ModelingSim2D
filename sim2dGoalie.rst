package Goalie


datatype Point {
	x: int
	y: int
	pos: int
}

datatype WorldModel {
	gameMode: string
	isKickable: boolean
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
	stop ( )
	doDribble ( )
}

interface ShootI {
	doShoot()
}

interface CatchI {
	doCatch()
}

interface TackleI {
	doTackle()
}

interface ClearBallI {
	doClearBall()
}

interface BodyInterceptI {
	doBodyIntercept()
}

stm GoalieStm {
	var wm : server::WorldModel
	var insideGoalieArea : boolean
	var bodyInterceptAct : boolean
	var isTacklePossible : boolean
	var blockPoint : Point
	var agent : PlayerAgent
	
	var catchable : boolean
	
	input context {  uses server::UpdateWorldModelGoalieI  }
	output context { requires MovementI requires CatchI requires TackleI requires ClearBallI requires BodyInterceptI
		
	}
	cycleDef cycle == 1
	
	initial i0

	state SdoCatch {
		entry insideGoalieArea = isInOurPenaltyArea ( agent ); 
		catchable = isCatchable(agent)
	}

	state SClearBall {
	}
	state SdoTackle {
		entry isTacklePossible = checkTackle (agent)
	}
	state SdoMove {
		// entry bodyInterceptAct = checkBody (wm.ball); blockPoint = calculateBlockPoint(wm.ball, wm.goalPosition)
	}
	junction j3
	junction j4
	junction j5
	junction j6

	final f0
	transition t0 {
		from i0
		to SdoCatch
	}
	transition t5 {
		from SdoCatch
		to j4
	}
	transition t13 {
		from j4
		to j3
		condition wm . catchable /\ insideGoalieArea
		action $ doCatch ( )
	}
transition t14 {
		from j4
		to SClearBall
		condition not ( wm . catchable /\ insideGoalieArea )
	}
transition t15 {
		from SClearBall
		to j5
	}
	transition t16 {
		from j5
		to j3
		condition wm . isKickable
		action $ doClearBall ( )
	}
	transition t17 {
		from j5
		to SdoTackle
		condition not wm . isKickable
	}
	transition t6 {
		from SdoTackle
		to j6
	}
	transition t10 {
		from j6
		to j3
		condition isTacklePossible
		action $ doTackle ( )
	}
	transition t18 {
		from j6
		to SdoMove
		condition 
	not isTacklePossible
	}
	transition t1 {
		from j3
		to f0
	}
transition t2 {
		from SdoMove
		to j3
		action $ doMove(agent)
	}
}

function checkBody(ball : server::Point) : boolean {}
function isInOurPenaltyArea(agent : PlayerAgent) : boolean { }
function checkTackle(agent: PlayerAgent) : boolean { }
function calculateBlockPoint(ball : Point , goalPos : Point) : Point { }
function isCatchable(agent: PlayerAgent) : boolean {}
function isKickable(agent: PlayerAgent): boolean {}
