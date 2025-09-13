
/*
 update 
   this version has non working things
   or things i dont remember why i added 
   removed
   
   support added for solverst to be copied
   with copypose

*/


global copiedRot = quat 0 0 0 1
global vecObj = #()
global vecRot = #()
global vecPos = #()

global vecLeg = #()
global vecArm = #()
global vecBody = #()

--tool template
Rollout rolloutName "mirror test"
(  
	
  group "Misc"
  ( 
	button btnTcbRot "convTcb" across:3
   button btnMakeBone "makeBone"
  --  button btnMirSel "mirx sel"  -- used to mirror arm bones
    button btnTopoly "topoly"
 )
  
	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        (   converttopoly a )
    )--topoly

  
   fn vertCopySel g = 
   (
        m = snapshot g
          
        converttomesh m
        local trans
        local i, num
        num = meshop.getnumverts m
          
          m.pos = point3 0 0 0 
          m.rotation = quat 0 0 0 1 
          
          
          trans = m.transform
          
        for i = 1 to num do
        (
            v =  in coordsys trans getvert m i
            v.x *= -1
            setvert m i v
        )--nexti
        
        b = Normalmodifier();    b.flip = true; addModifier m b
        
        converttopoly m
        
        m.parent = undefined
        m.pos.controller.value = copy g.pos.controller.value
        m.rotation.controller.value = copy g.rotation.controller.value
        
        m
        --select m  
      )--vertcopysel
   
    --only works if skeleton is not rotated   
    fn meshCopyTest = 
    (
        local vec = #()
        local mpos, mrot
        for g in selection do
        (
          mpos = g.pos
          mrot = g.rotation
           m = vertcopysel g        
           append vec m
          mpos.x *=-1
          m.pos = mpos
          m.rotation.controller.value.y*=-1
          m.rotation.controller.value.z*=-1
         -- m.rotation.controller.value.x*=-1
            m.parent = undefined
          --mrot.w *=-1
          --m.rotation = mrot
        )--nextg        
          select vec
    )--meshcopy
    
    on btnMirSel pressed do 
    (
     meshCopyTest()    
        
    )--btnmirsel
  on btnMakeBone pressed do
  (
  --  sf = 1.0 

   -- fn scaleVec vec s  =  (	num = vec.count;	for i = 1 to num do	( vec[i] *= s ) ) 

    vecIndex_bone = #([34,35,36],[36,33,34],[38,39,40],[40,37,38],[42,43,44],[44,41,42],
    [2,4,8],[8,6,2],[13,16,8],[8,4,13],[9,10,11],[11,12,9],[3,1,10],[10,9,3],[1,5,11],[11,10,1],
    [5,7,12],[12,11,5],[7,3,9],[9,12,7],[4,2,14],[14,13,4],[6,8,16],[16,15,6],[2,6,15],[15,14,2],
    [46,47,48],[48,45,46],[1,3,18],[18,17,1],[3,13,19],[19,18,3],[13,14,20],[20,19,13],[14,1,17],
    [17,20,14],[5,15,22],[22,21,5],[15,16,23],[23,22,15],[16,7,24],[24,23,16],[7,5,21],[21,24,7],
    [1,14,26],[26,25,1],[14,15,27],[27,26,14],[15,5,28],[28,27,15],[5,1,25],[25,28,5],[13,3,30],
    [30,29,13],[3,7,31],[31,30,3],[7,16,32],[32,31,7],[16,13,29],[29,32,16],[17,18,34],[34,33,17],
    [18,19,35],[35,34,18],[19,20,36],[36,35,19],[20,17,33],[33,36,20],[21,22,38],[38,37,21],
    [22,23,39],[39,38,22],[23,24,40],[40,39,23],[24,21,37],[37,40,24],[25,26,42],[42,41,25],[26,27,43],
    [43,42,26],[27,28,44],[44,43,27],[28,25,41],[41,44,28],[29,30,46],[46,45,29],[30,31,47],[47,46,30],
    [31,32,48],[48,47,31],[32,29,45],[45,48,32]) 
    vecVert_bone = #([16,-28.348,-16],[6.55314,35.652,-6.55315],[-16,-28.348,-16],[-6.55315,35.652,-6.55315],
    [16,-28.348,16],[6.55314,35.652,6.55315],[-16,-28.348,16],[-6.55315,35.652,6.55315],[-10.8103,-35.652,-10.8103],
    [10.8103,-35.652,-10.8103],[10.8103,-35.652,10.8103],[-10.8103,-35.652,10.8103],[-11.2766,3.652,-11.2766],
    [11.2766,3.652,-11.2766],[11.2766,3.652,11.2766],[-11.2766,3.652,11.2766],[7.39468,-20.9877,-14.9136],
    [-7.39467,-20.9878,-14.9136],[-4.84409,-3.70825,-12.363],[4.8441,-3.70825,-12.363],[7.39468,-20.9877,14.9136],
    [4.8441,-3.70825,12.363],[-4.84409,-3.70825,12.363],[-7.39467,-20.9878,14.9136],[14.9136,-20.9877,-7.39467],
    [12.363,-3.70825,-4.84409],[12.363,-3.70825,4.8441],[14.9136,-20.9877,7.39467],[-12.363,-3.70825,-4.84409],
    [-14.9136,-20.9878,-7.39467],[-14.9136,-20.9878,7.39467],[-12.363,-3.70825,4.8441],[4.59554,-19.5275,-24.8064],
    [-4.59553,-19.5275,-24.8064],[-4.84409,-2.248,-22.2558],[4.8441,-2.248,-22.2558],[4.59554,-19.5275,24.8064],
    [4.8441,-2.248,22.2558],[-4.84409,-2.248,22.2558],[-4.59553,-19.5275,24.8064],[24.8064,-19.5275,-4.79376],
    [22.2558,-2.248,-4.84409],[22.2558,-2.248,4.8441],[24.8064,-19.5275,4.79376],[-22.2558,-2.24801,-4.84409],
    [-24.8064,-19.5275,-4.79376],[-24.8064,-19.5275,4.79376],[-22.2558,-2.24801,4.8441]) 


    --scaleVec vecVert_bone sf
     m = mesh  vertices:vecVert_bone  faces:vecIndex_bone 
     m.name = uniquename("bone") 
     m.renderable = false 
     m.backfacecull = true 
     m.rotation.controller = tcb_rotation()	
     m.rotation = quat 0.0 0.0 0.0 1.0 
     --m.pos = [0.0*sf,0.0*sf,0.0*sf] 
     m.pos = [0.0,0.0,0.0] 
     m.wirecolor = color 26.0 177.0 148.0 
     mesh_bone = m 
      
  )--makebone 
   
  
  on btnTcbRot pressed do 
  (
	  for g in selection do
	  (
		g.rotation.controller = tcb_rotation()	  
	  )
  )--ontbtn
  
  /*
  group "Mirror"
  (
 	  button btnTest "mirror Z" across: 3
	  button btnMirx "mirror X"
	  button btnMiry "mirror Y"
  )
  */
  
  group "rotate"
  (
	 button btnRotX "rotx 30" across:6
	 button btnRotXn "rotx -30"
	 button btnRotY "roty 30" 
	 button btnRotYn "roty -30"
	 button btnRotZ "rotz 30" 
	 button btnRotZn "rotz -30"
  )	
  group "smallrotate"
  (
	 button btnRotXx "rotx 10" across:6
	 button btnRotXnx "rotx -10"
	 button btnRotYx "roty 10" 
	 button btnRotYnx "roty -10"
	 button btnRotZx "rotz 10" 
	 button btnRotZnx "rotz -10"
  )	
	
	on btnTest pressed do
	(
		animate on
		(
			local a, q
			a = selection[1]
			q = copy a.rotation.controller.value
			q.x *=-1
			q.y *=-1
			--q.z *=-1
			q.w *=-1
			a.rotation.controller.value = q
		)
	)--mirz
	
	on btnMirx pressed do
	(
		animate on
		(
			local a, q
			a = selection[1]
			q = copy a.rotation.controller.value
			--q.x *=-1
			q.y *=-1
			q.z *=-1
			q.w *=-1
			a.rotation.controller.value = q
		)
	)--mirx
	
		
	on btnMiry pressed do
	(
		animate on
		(
			local a, q
			a = selection[1]
			q = copy a.rotation.controller.value
		    q.x *=-1
			--q.y *=-1
			q.z *=-1
			q.w *=-1
			a.rotation.controller.value = q
		)
	)--mirx
	
	
	fn rotThing a xr yr zr = 
  (
  	animate on
		(
			local q, w
			q = copy a.rotation.controller.value
			w = matrix3 1
      rotatex w xr
      rotatey w yr
      rotatez w zr
      rotate w q
      q = w as quat
			a.rotation.controller.value = q
		)
	  
  )
		
	on btnRotX pressed do	(			a = selection[1]; rotThing a 30 0 0 	)
	on btnRotXn pressed do	(			a = selection[1]; rotThing a -30 0 0 	)
	on btnRotY pressed do	(			a = selection[1]; rotThing a 0 30 0  	)
	on btnRotYn pressed do	(			a = selection[1]; rotThing a 0 -30 0  	)
	on btnRotZ pressed do	(			a = selection[1]; rotThing a 0 0 30  	)
	on btnRotZn pressed do	(			a = selection[1]; rotThing a  0 0 -30  	)

    on btnRotXx pressed do	(			a = selection[1]; rotThing a 10 0 0 	)
	on btnRotXnx pressed do	(			a = selection[1]; rotThing a -10 0 0 	)
	on btnRotYx pressed do	(			a = selection[1]; rotThing a 0 10 0  	)
	on btnRotYnx pressed do	(			a = selection[1]; rotThing a 0 -10 0  	)
	on btnRotZx pressed do	(			a = selection[1]; rotThing a 0 0 10  	)
	on btnRotZnx pressed do	(			a = selection[1]; rotThing a  0 0 -10  	)

  /*
  -- what was this used for again?
	group "setTime"
	(
    button setStart "setstart" across:3
    button setEnd "setend"
    button resetAnim "reset"    
  )
*/

	group "copyFrame"
	(
	  edittext timeInfo "saved: " text:"none" readOnly:true fieldWidth:60 bold:false
 	  --  (sliderTime / ticksPerFrame) as integer
 	   --button testFrame "getframetime"
       button makeKey "makekeysel" across:2
	   button copyPose "copyposesel" 
	   button makeKeyForce "makekey" across:3
	   button copyPoseForce "copypose" 
	   button pastePose "pastepos"
	)
  
  group "copyRot"
 (
    button copyrot "copyrot" across:2
    button pasterot "pasterot"  
 )
  
  on setStart pressed do 
  (  animationRange = interval sliderTime animationRange.end   )

  on setEnd pressed do 
  (  animationRange = interval animationRange.start sliderTime   )

  on resetAnim pressed do 
  (  animationRange = interval 0f 100f   )

/*	
	on testFrame pressed do 
	(
      local k
     k = (sliderTime / ticksPerFrame) as integer
			timeInfo.text = k as string
	)--ontest
	*/
  
  group "skin"
  (
    button btnAutoSkel "autoskin sel" across:3
    button btnFreezeSkin "freeze skin"
	button btnUnFreezeSkin "unfreeze skin"
  )
  
	  fn autoSkin g = 
	(
		sk = g.modifiers["Skin"]
		if (sk != undefined) then
		( deletemodifier g sk )
		
		sk = skin()
		sk.rigidvertices = true
		sk.bonelimit = 1
		addmodifier g sk ui:on
		
		for a in geometry do
		(
			if (a == g) then continue
			if (a.name == "base") then continue
			if ((findstring a.name "gun") != undefined) then continue
			
			skinops.addbone sk a 0
		)
		
	)--autoskin
	

	on btnUnFreezeSkin pressed do
	(
	 for g in geometry do
	 (
		sk = g.modifiers["Skin"]
		if (sk != undefined) then
		 ( unfreeze g )
	 )		 
	)--unfreeze
	
	on btnFreezeSkin pressed do 
	(
	 for g in geometry do
	 (
		sk = g.modifiers["Skin"]
		if (sk != undefined) then
		 ( freeze g )
	 )		
	)--onfreeze
	
	on btnAutoSkel pressed do
	(
	   g = selection[1]
	  if (g != undefined) then
		( autoSkin g )
	)--autoskel





  on makeKey pressed do
  (    
    vec = selection    
    if (vec.count <= 0) then ( vec = geometry )
    animate on
    (
     for g in vec do
     (
       format "g % % \n" g (superclassof g)
       if (superclassof g == GeometryClass) then
       (
         if (g.modifiers["Skin"] == undefined) then
          (
           g.rotation.controller.value = copy g.rotation.controller.value
           g.position.controller.value = copy g.position.controller.value
           selectMore  g
          )
       )
     )
   )
  )--makekey

  on makeKeyForce pressed do
  (    
    vec = geometry    
    animate on
    (
     for g in vec do
     (
       format "g % % \n" g (superclassof g)
       if (superclassof g == GeometryClass) then
       (
         if (g.modifiers["Skin"] == undefined) then
          (
           g.rotation.controller.value = copy g.rotation.controller.value
           g.position.controller.value = copy g.position.controller.value
           selectMore  g
          )
       )
     )
   )
  )--makekeyforce

  
  on copyrot pressed do 
  (
    a = selection[1]
    if (a!= undefined and superclassof a == geometryclass) then
    ( copiedrot = copy a.rotation.controller.value )  
  )--copyrot
  
  on pasterot pressed do
  (  
    a = selection[1]
    animate on (
      if (a!= undefined and superclassof a == geometryclass) then
      ( a.rotation.controller.value = copy copiedrot )  
    )
  )--pasterot
  
  fn copyPoseFunc forceAll = 
  (
    local addpose
	local o 
	  	  
	addpose = false;
    vecObj = #();  vecRot = #();  vecPos = #()
    vec = selection
    if (vec.count <= 0 or forceAll == true) then 
	  ( 
		  vec = #()
		  for o in geometry do ( append vec o )
	      for o in helpers do ( append vec o )
	  )--endif
	  
    for g in vec do
    (      
		addpose = false;
       if (superclassof g == GeometryClass) then (
         if (g.modifiers["Skin"] == undefined) then
          ( addpose = true; ) )
		  
	   if (superclassof g == Helper) then 
	   ( addpose = true;  )
		  
	  if (addpose == false) then
		  (   format "no pose % \n" g )
		  
	   if (addpose) then
	   (
		  format "add pose % \n" g
          append vecObj g
          append vecRot (copy g.rotation.controller.value)
          append vecPos (copy g.position.controller.value)
       )--endif 
	   
    )--nextg
	
     local k
     k = (sliderTime / ticksPerFrame) as integer
			timeInfo.text = k as string
	  
  )--copyposefunc
  

--copy selected
  on copyPose pressed do ( copyPoseFunc false )
 
--copypose
  on copyPoseForce pressed do ( copyPoseFunc true ) 
  
  on pastePose pressed do 
  (
    animate on 
    (  
      local num, i
      num = vecObj.count
      for i = 1 to num do
      (
        g = vecObj[i]
        g.position.controller.value = vecPos[i]
        g.rotation.controller.value = vecRot[i]
      )
    )
  )--pastepose


  /*
  on copyPoseForce pressed do
  (
    vecObj = #();  vecRot = #();  vecPos = #()
    vec = geometry
    for g in vec do
    (      
       if (superclassof g == GeometryClass) then (
         if (g.modifiers["Skin"] == undefined) then
          (
          append vecObj g
          append vecRot (copy g.rotation.controller.value)
          append vecPos (copy g.position.controller.value)
          )
       )
    )
     local k
     k = (sliderTime / ticksPerFrame) as integer
			timeInfo.text = k as string
  )--copyposeforce
*/
  
  fn getObjRot oname = 
  (
    local ret
    local a
    a = getnodebyname oname
    if (a != undefined ) then
    (
      ret = copy a.rotation.controller.value
    )  else ( ret = quat 0 0 0 1 )
    ret
  )--getobjrot
  
  fn setObjRot oname rot =
  (
    local a  
    a = getnodebyname oname
    if (a != undefined ) then
    ( a.rotation.controller.value = rot )    
  )--setobjrot
  
  fn mirrObjY oname = 
  (
    local a  
    a = getnodebyname oname
    if (a != undefined ) then
    (
  			q = copy a.rotation.controller.value
		    q.x *=-1
		  	--q.y *=-1
		 	 q.z *=-1
 			 q.w *=-1
			 a.rotation.controller.value = q
    )
  )--mirry

   fn mirrObjZ oname = 
  (
    local a  
    a = getnodebyname oname
    if (a != undefined ) then
    (
  			q = copy a.rotation.controller.value
		    q.x *=-1
		  	q.y *=-1
		 	 --q.z *=-1
 			 q.w *=-1
			 a.rotation.controller.value = q
    )
  )--mirrz

   fn mirrObjX oname = 
  (
    local a  
    a = getnodebyname oname
    if (a != undefined ) then
    (
  			q = copy a.rotation.controller.value
		    --q.x *=-1
		  	q.y *=-1
		 	 q.z *=-1
 			 q.w *=-1
			 a.rotation.controller.value = q
    )
  )--mirrx
  
  /*
 group "copylegrot"
  (
    button copyLeg "copyleg" across:3
    button pasteLeg "pasteleg"    
    button pasteLegOpp "pasteleg opp"    
  )
  */
  
  on copyLeg pressed do
  (
    --paste opposite: mirror Y
     vecLeg[1] = getObjRot "upperleg_green"
     vecLeg[2] = getObjRot "lowerleg_green"
     vecLeg[3] = getObjRot "feet_green"
     vecLeg[4] = getObjRot "upperleg_blue"
     vecLeg[5] = getObjRot "lowerleg_blue"
     vecLeg[6] = getObjRot "feet_blue"
      
  )--copyleg
  
  on pasteLeg pressed do
  (
    if (vecLeg.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "upperleg_green" vecLeg[1]
       setObjRot "lowerleg_green"  vecLeg[2]
       setObjRot "feet_green"         vecLeg[3]
       setObjRot "upperleg_blue"    vecLeg[4]
       setObjRot "lowerleg_blue"    vecLeg[5]
       setObjRot "feet_blue"           vecLeg[6]
    )
    
  )--pasteleg
  
  on pasteLegOpp pressed do
  (
    if (vecLeg.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "upperleg_green" vecLeg[4]
       setObjRot "lowerleg_green"  vecLeg[5]
       setObjRot "feet_green"         vecLeg[6]
       setObjRot "upperleg_blue"    vecLeg[1]
       setObjRot "lowerleg_blue"    vecLeg[2]
       setObjRot "feet_blue"           vecLeg[3]
/*
      mirrObjY "upperleg_green"
      mirrObjY "lowerleg_green"
      mirrObjY "feet_green"        
      mirrObjY "upperleg_blue"  
      mirrObjY "lowerleg_blue"   
      mirrObjY "feet_blue"          
*/
      
      mirrObjZ "upperleg_green"
      mirrObjZ "lowerleg_green"
      mirrObjZ "feet_green"        
      mirrObjZ "upperleg_blue"  
      mirrObjZ "lowerleg_blue"   
      mirrObjZ "feet_blue"          

                  
    )
    
  )--pastelegopposite
  	  
  /*
   group "copyarmot"
  (
    button copyArm "copyarm" across:3
    button pasteArm "pastearm"    
    button pasteArmOpp "pastearm opp"    
  )
*/
  
  
    on copyArm pressed do
  (
    --paste opposite: mirror Y
     vecArm[1] = getObjRot "should_green"
     vecArm[2] = getObjRot "upperarm_green"
     vecArm[3] = getObjRot "lowerarm_green"
     vecArm[4] = getObjRot "hand_green"
  
     vecArm[5] = getObjRot "should_blue"
     vecArm[6] = getObjRot "upperarm_blue"
     vecArm[7] = getObjRot "lowerarm_blue"
     vecArm[8] = getObjRot "hand_blue"
      
  )--copyArm
  
  on pasteArm pressed do
  (
    if (vecArm.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "should_green"       vecArm[1]
       setObjRot "upperarm_green"     vecArm[2]
       setObjRot "lowerarm_green"     vecArm[3]
       setObjRot "hand_green"         vecArm[4]
     
       setObjRot "should_blue"        vecArm[5]
       setObjRot "upperarm_blue"      vecArm[6]
       setObjRot "lowerarm_blue"      vecArm[7]
       setObjRot "hand_blue"          vecArm[8]
    )
    
  )--pasteArm
  
  on pasteArmOpp pressed do
  (
    if (vecArm.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "should_green"       vecArm[5]
       setObjRot "upperarm_green"     vecArm[6]
       setObjRot "lowerarm_green"     vecArm[7]
       setObjRot "hand_green"         vecArm[8]
     
       setObjRot "should_blue"        vecArm[1]
       setObjRot "upperarm_blue"      vecArm[2]
       setObjRot "lowerarm_blue"      vecArm[3]
       setObjRot "hand_blue"          vecArm[4]
      
      mirrObjY "should_green"    
      mirrObjY "upperarm_green"
      mirrObjY "lowerarm_green"
      mirrObjY "hand_green"                        
      mirrObjY  "should_blue"     
      mirrObjY  "upperarm_blue"
      mirrObjY  "lowerarm_blue"
      mirrObjY  "hand_blue"       
      
      mirrObjZ "should_green"    
      mirrObjZ "upperarm_green"
      mirrObjZ "lowerarm_green"
      mirrObjZ "hand_green"                        
      mirrObjZ  "should_blue"     
      mirrObjZ  "upperarm_blue"
      mirrObjZ  "lowerarm_blue"
      mirrObjZ  "hand_blue"       
                      /*
      mirrObjX "should_green"    
      mirrObjX "upperarm_green"
      mirrObjX "lowerarm_green"
      mirrObjX "hand_green"                        
      mirrObjX  "should_blue"     
      mirrObjX  "upperarm_blue"
      mirrObjX  "lowerarm_blue"
      mirrObjX  "hand_blue"       
      */
    )
    
  )--pasteArm
  
  
  
  /*
 group "copybody"
  (
    button copyBody "copybody" across:3
    button pasteBody "pastebody"    
    button pasteBodyOpp "pastebody opp"    
  )
*/
  
  
  
   on copyBody pressed do
  (
     vecBody[1] = getObjRot "head"
     vecBody[2] = getObjRot "neck"
     vecBody[3] = getObjRot "rib"
     vecBody[4] = getObjRot "midrib"
     vecBody[5] = getObjRot "lowrib"
     vecBody[6] = getObjRot "hip"      
  )--copyBody
  
  on pasteBody pressed do
  (
    if (vecBody.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "head"    vecBody[1]
       setObjRot "neck"    vecBody[2]
       setObjRot "rib"      vecBody[3]
       setObjRot "midrib"    vecBody[4]
       setObjRot "lowrib"    vecBody[5]
       setObjRot "hip"       vecBody[6]
    )
    
  )--pasteBody
  
  on pasteBodyOpp pressed do
  (
    if (vecBody.count == 0) then 
    ( return 0 )
    
    animate on
    (
       setObjRot "head"    vecBody[1]
       setObjRot "neck"    vecBody[2]
       setObjRot "rib"      vecBody[3]
       setObjRot "midrib"    vecBody[4]
       setObjRot "lowrib"    vecBody[5]
       setObjRot "hip"       vecBody[6]
    )
    
    mirrObjZ "head"  
    mirrObjZ "neck"  
    mirrObjZ "rib"   
    mirrObjZ "midrib"
    mirrObjZ "lowrib"
    mirrObjZ "hip"   
    
  )--pasteBodyOpp
  
  
  	group "timerange"
	 (
     button btnResetRange100 "Reset 100"  across:3
     button btnResetRange200 "Reset 200"         
     button btnResetRange300 "Reset 300"          
	)
		 
    on btnResetRange100 pressed do    (  animationrange = interval 0 100 )
    on btnResetRange200 pressed do    (  animationrange = interval 0 200 )
    on btnResetRange300 pressed do    (  animationrange = interval 0 300 )

    group "creature animrange"
    (
        
       button btnSetBase "Base"  across:3
       button btnSetStop "Stand"  
       button btnSetRun "Run"  
        
       button btnSetAim "Aim"   across:6
       button btnSetFire1 "Fire1"  
       button btnSetFire2 "Fire2"  
        button btnSetJump "Jump"   
        button btnSetLand "Land"   
        button btnSetJumpLand "JumpLand"   

       button btnSetHurt1 "Hurt1"   across:6
       button btnSetHurt2 "Hurt2"  
       button btnSetDef "Defeat"           
       button btnSetDfall "Dfall"  
       button btnSetDland "Dland"          
       button btnSetBodyhit "Bodyhit"  
    )
    
    on btnSetBase pressed do    (  animationrange = interval 0 3 )
    on btnSetStop pressed do    (  animationrange = interval 5 9 )
    on btnSetRun pressed do    (  animationrange = interval 10 30 )
    on btnSetAim pressed do    (  animationrange = interval 35 39 )
    on btnSetFire1 pressed do    (  animationrange = interval 40 44 )
    on btnSetFire2 pressed do    (  animationrange = interval 46 50 )

    on btnSetJumpLand pressed do    (  animationrange = interval 55 66 )
    on btnSetJump pressed do    (  animationrange = interval 55 60 )
    on btnSetLand pressed do    (  animationrange = interval 60 66 )
    
    on btnSetHurt1 pressed do    (  animationrange = interval 66 72 )
    on btnSetHurt2 pressed do    (  animationrange = interval 73 79 )
    on btnSetDef pressed do    (  animationrange = interval 80 95 )
    on btnSetDfall pressed do    (  animationrange = interval 80 85 )
    on btnSetDland pressed do    (  animationrange = interval 86 95 )
    on btnSetBodyhit pressed do    (  animationrange = interval 96 99 )
  
	
)--rolloutName

try  (   closeRolloutFloater toolName )  catch ( )
global toolName = newRolloutFloater "animation tool v3.1" 350 590 50 50
addRollout rolloutName toolName




