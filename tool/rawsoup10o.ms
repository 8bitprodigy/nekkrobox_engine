
--dirName = "d:\\max2\\"
dirName = "d:\\max2\\raw\\"
--mapName = "stair"
mapName = "ballpark" -- todo -- add mapname object
skinDir = "d:\\max2\\mapskin\\"
    
w_optSave = 0
w_bakedchan = 0
w_bakevert = 0

placeFrontView= 0

wbase = 0.5 -- 1.0  -- 512 * wbase

wmatlist = #()

actmode = "actor"

--todo -- hide and show all viszones


-- new -- hidden geo is exported
-- so i can see through ceilingful

global autoGridSize = 64.0f -- 16.0

	fn turnToBrush a =
	(
		a.backfacecull = false
		a.allEdges = true
		a.renderable = false		
        a.visibility = bezier_float() 
        a.visibility.controller.value = 0.5     

	)--tobrush
    
	
 fn callGridFix obj callback =
    (
        --hijack autogrid and set the proper spacing
        --(as it ignores the system value)
    	--format "%: %\n" callback obj.name
        if (classof obj  == grid) then
        (
			obj.length = autoGridSize * 16
			obj.width =   autoGridSize* 16
            obj.grid = autoGridSize
        )
    )--endif

fn remGridFix = 
(
	callbacks.removeScripts  id:#newObjs
)--remgridfix

fn autoGridFix =
(
	 
	callbacks.removeScripts  id:#newObjs

	callbacks.addScript #nodeCreated "callGridFix (callbacks.notificationParam()) #nodeCreated" id:#newObjs
    callbacks.addScript #sceneNodeAdded "callGridFix (callbacks.notificationParam()) #sceneNodeAdded" id:#newObjs
)--autogridfix


fn reselect = 
(
   if (selection.count == 1) then
    ( select selection[1] )
) 

fn placeFrontCam b dist =
(
	local wp, wd
	local ms
   wp = (inverse(getViewTM())).row4
   wd = -(inverse(getViewTM())).row3
   b.pos = wp + wd * dist    
   ms = 128 
	b.pos.x = floor(b.pos.x / ms) *ms
	b.pos.y = floor(b.pos.y / ms) *ms
	b.pos.z = floor(b.pos.z / ms) *ms
 )--placefrontcam
	

	fn makeSolidBox aw ad ah  wseg gseg hseg =
    (
        a = box()
         a.width = aw * wbase
         a.length = ad * wbase
         a.height = ah * wbase
         a.mapcoords = true
         a.lengthsegs  = gseg
         a.widthsegs  = wseg
         a.heightsegs  = hseg
         a.allEdges = true

       -- b = Normalmodifier();    addModifier a b 
       -- b.flip = true
        converttopoly a
		
		if (placeFrontView == 1) then
		( placeFrontCam a (aw*wbase*4) )
		
		
       a    		
    )--makesolid
	
	fn makePlane aw ad wseg hseg  =
	(
		a = plane()
		a.width = aw * wbase
		a.length = ad * wbase
		a.mapcoords = true
		a.lengthsegs = hseg
		a.widthsegs = wseg
        a.allEdges = true
		
		if (placeFrontView == 1) then
		( placeFrontCam a (aw*wbase*4) )
		
		converttopoly a
		a
	)
	
    fn makeEmptBox aw ad ah  wseg gseg hseg =
    (
        a = box()
         a.width = aw * wbase
         a.length = ad * wbase
         a.height = ah * wbase
         a.mapcoords = true
         a.lengthsegs  = gseg
         a.widthsegs  = wseg
         a.heightsegs  = hseg
         a.allEdges = true
        
        b = Normalmodifier();    addModifier a b 
        b.flip = true
        converttopoly a
		
		 if (placeFrontView == 1) then
		( placeFrontCam a (aw*wbase*4) )
		
       a    
    )--makeemptbox
    
    -- so far only used to check for sky 
    fn getSkinName g =
    (
      if (g.material == undefined)  then
      ( "none" )
      else if (classof g.material == Multimaterial) then
      ( "multi" )
      else
      (
        bmtex =  g.material.diffusemap
         if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
         (
         skinName = (getfilenamefile bmtex.filename)  
         )
        skinName
      )
    )--getskinname
	
	
	--get meshes for lightmap 
 fn getLightVec =
  (
  local g; local vecExp
    vecExp = #()    
    for g in geometry do
        (    
          if ((getUserProp g "noexport" != 1)   and (getUserProp g "nobake" != 1)   ) then
          (
            if (g.renderable /* and g.isHidden == false*/) then
            (
                if (g.castShadows == true) then
                (
                   if ((getSkinName g) == "sky") then ()
                   else 
                    (    append vecExp g     )
                )--castshad
            )--endifrenderable
          )--endifnoexport
        )--nextg
        format "vecExp % % \n" vecExp.count vecExp
    vecExp
  )--getlightvec
  
 fn removeLightUv vec =
 (
	 local g
	 --get rid of unwrap
	  for g in vec do
        (
          ep = g.modifiers[#uvLmap]
          if (ep != undefined) then    (  deletemodifier g ep  )
        )--nextg
 )---removeuv

 fn makeLightUv mwid vec=
  (
    local g, ep;    local muv;    local spcing
      
     --get rid of old unwrap
        for g in vec do
        (
          ep = g.modifiers[#uvLmap]
          if (ep != undefined) then         (    deletemodifier g ep  )
        )--nextg
        
    
    muv = uvwunwrap()
    muv.setApplyToWholeObject true
    muv.setMapChannel 2
    muv.name = "uvLmap"
  addmodifier vec muv ui:on
    select vec
    subobjectlevel = 3
    spcing =  1.0 / (mwid) -- /2.0)
    spcing *= 4
    format "spacing % \n" spcing    
    muv.setMax5Flatten false 
    --muv.flattenMap 30.0  #() spcing true 0 true true  
    muv.flattenMap 80.0  #() spcing true 0 true true  
  )--makeuv
  
  
	
	
  global redrawviews_cb_function --ensure variable visibility
  global wclamp = false -- to be extra safe (unregister not always works
  
  fn redrawviews_cb_function =
(
	---format "wclamp % \n" wclamp
  if (walkThroughOps.isActive and wclamp == true) then
 (    
     --print "Redraw Test 1"
   if (viewport.numViews == 4) then
   (     viewPort.activeViewport = 4  )
     else  (     viewPort.activeViewport = 1  )
     
    m = inverse(viewport.gettm())
        
            p = m.row4
        	rp = ray p [0,0,-1]
            vec = intersectRayScene  rp
            k = (copy m.row4.z) - 512
            if (vec.count > 0) then
            ( 
                 for v in vec do
                 (
			    	 if (k < v[2].pos.z) then ( k = v[2].pos.z)                     
                 )     
                m.row4.z = k + 128 + 16
            )
    m = inverse(m)
    viewport.settm m
    )--endif
)--onredraw

/*
unregisterRedrawViewsCallback redrawviews_cb_function
registerRedrawViewsCallback redrawviews_cb_function
  */
fn setClampOn = 
(
	wclamp = true
	unregisterRedrawViewsCallback redrawviews_cb_function
	registerRedrawViewsCallback redrawviews_cb_function
)---clampon


fn setClampOff = 
(
	wclamp = false
	unregisterRedrawViewsCallback redrawviews_cb_function
	-- registerRedrawViewsCallback redrawviews_cb_function
)--clampoff
  
  
fn setVertAlpha a  val =
(
    if (a!=undefined ) then
    (
        converttopoly a
        num = a.GetNumVertices()
        polyop.setVertSelection a #{1..num}
        c = color val val val
        a.SetVertexColor  c #Alpha
    )--endif
)--setvalpha



 
    fn getLastKey a =
    (
        local kmin, kmax
        local ks, ke

        m = gettimerange a.pos.controller[1].controller
         kmin = (m.start/ticksPerFrame) as integer
         kmax = (m.end/ticksperframe) as integer

        m = gettimerange a.pos.controller[2].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)

        m = gettimerange a.pos.controller[3].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
        
        m = gettimerange a.rotation.controller[1].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
         
        m = gettimerange a.rotation.controller[2].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)

        m = gettimerange a.rotation.controller[3].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
                	
		if (kmax < -1000) then ( kmax = 0.0 )

      kmax  
    )--getlast
    
    
    
  
	fn getFirstKey a =
    (
        local kmin, kmax
        local ks, ke


        m = gettimerange a.pos.controller[1].controller
         kmin = (m.start/ticksPerFrame) as integer
         kmax = (m.end/ticksperframe) as integer

        m = gettimerange a.pos.controller[2].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)

        m = gettimerange a.pos.controller[3].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
        
        m = gettimerange a.rotation.controller[1].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
         
        m = gettimerange a.rotation.controller[2].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)

        m = gettimerange a.rotation.controller[3].controller
         ks = (m.start/ticksPerFrame) as integer
         ke = (m.end/ticksperframe) as integer
         if (ks<kmin)then(kmin = ks)
         if (ke>kmax)then(kmax=ke)
                
		 if (kmin < -1000) then ( kmin = 0.0 )
      kmin  
    )--getfirst

fn addSpecToSel specname = 
(
	 vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
		local spec
		  spec = getuserprop g "spec"
	     if (spec == undefined) then (spec = "")
		 if (findString spec specname == undefined) then
		  ( spec += "_"+ specname  )		
		setuserprop g "spec" spec		  
      )--endif
    )--nextg
  if (vec.count == 1) then	 ( select vec[1] )
)--addspecsel
   
fn addExtraToSel extraname = 
(
	 vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        local extra
		    extra = getuserprop g "extra"
	     if (extra == undefined) then (extra = "")
       if (findString extra extraname == undefined) then
		    ( extra += "_"+ extraname  )		
          setuserprop g "extra" extra		  
      )--endif
    )--nextg
  if (vec.count == 1) then	 ( select vec[1] )
)--addextrasel
   
  

Rollout rawMapRoll "MDX4 map RAW"
(
	/*
	--no longer needed or used
	--but could be useful for reference
 button saveSoup   "Save soup " across:3
 button saveZone   "Save zone data"
 button saveMover  "Save Mover data"
 button saveScript "Save Default Script" across:3
 button saveLight  "Save Light Script"
 button saveBlock  "Save block" 
	*/
 /* button saveTransp "Save transp"  */  -- ignore in lmap instead -- somehow 
 button saveTest "Save Testmap" across:3
 button saveBig "Full Testmap"
 button saveBigx "Full w lightmap"
	

  --todo check for a noexport prop? 
  fn getVec =
  (
    local vecRet = #()
    local vec 
    local tp 
      vec = geometry
      --first add the movers and only after that the rest of the actors       
      for g in vec do 
      (  
       if (((superclassof g) == GeometryClass) ) then
        ( 
          tp = getuserprop g "spec"
          if (tp == "mover" or tp == "deco") then  ( append vecRet g ) 
        )
      )--nextg
      
      for g in vec do 
      (  
       if (((superclassof g) == GeometryClass) ) then
        ( 
          tp = getuserprop g "spec"
          if (tp != "mover" and tp != "deco") then  ( append vecRet g ) 
        )
      )--nextg
            
    format "count % \n " vecRet.count
    vecRet  
  )--getvec
  
  
  


    fn writeStr  out str = 
    (
   --export string as char[32] (easier loading)
    --test with less than 4 chars 
      local s
      local num
      s = substring str 1 31
--writeByte out 255    
      writeString out s    
    num = s.count + 1
    --format " % 16 \n" num
  --  for i=num to 31 do ( format " 0 \n" ) 
        for i = num to 31 do  ( writeByte out 0  ) 
--writeByte out 255    
    
    )--writestr
      
  
	 
 fn doSaveLight dname imgw = 
 (
    out = openfile  (dname + "light.script") mode:"wt"
     
   --format "TRIW 64 \n" to:out
   --format "IMGW 512 \n" to:out
   --format "SHAD 0.0 \n" to:out
   
   --todo -- use the one used in lmap gen 
   format "SIZE % % \n" imgw imgw to:out
   format "SUN % % % \n" 255.0 255.0 255.0 to:out
   
   for h in lights do 
    (
      pos = in coordsys world  h.pos
      rot = in coordsys world h.rotation;
      rad = 4096
      spec ="light"
      type = "omni"
       if (h.type == #freeDirect) then ( type = "direct" )
       if (h.useFarAtten) then ( rad = h.farAttenEnd )
      
       if (type == "direct") then
       (
         format "DIR " to:out   
         pos = copy h.dir
         format " %  %  % "  pos.x pos.z (-pos.y)    to:out 
         format " %  %  % " h.color.r h.color.g h.color.b  to:out 
         format " % "  h.multiplier to:out
         format "\n" to:out
        
        continue          
        )--endif
  
      format "SPOT " to:out
      -- REM  X Y Z  R G B    INTENSITY    RADIUS
       format " %  %  % "  pos.x pos.z (-pos.y)    to:out 
       format " %  %  % " h.color.r h.color.g h.color.b  to:out 
        format " % "  h.multiplier to:out
        format " % "  rad to:out
      format "\n" to:out
      
      /*
       format " <zone  " to:out
       format " spec=\"%\" "  spec to:out
       format " cx=\"%\" cy=\"%\" cz=\"%\"  "  pos.x pos.z (-pos.y)    to:out 
       format " qx=\"%\" qy=\"%\" qz=\"%\"  qw=\"%\" "     rot.x rot.z -rot.y rot.w  to:out 
       format " rc=\"%\" gc=\"%\" bc=\"%\"   "  h.color.r h.color.g h.color.b  to:out 
       format " intense=\"%\" "  h.multiplier to:out
       format " rad=\"%\" "  rad to:out
       format " type=\"%\" "  type to:out
      
      format " /> \n " to:out   
      */
    )--nexth
    
    
   flush out
  close out
 )--dosavelight
 
 on saveLight pressed do
 (
	doSaveLight dirName 512
 )--savelight


 --numframe is actually endframe
 --might need to rename
 fn savePath g dname = 
(
	--dirName = "d:\\max2\\raw\\"
	--dname = dirName
	---g = geometry[1]
    local endframe
    local startframe
	out = openfile  (dname + g.name+".path") mode:"wt"
	format "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" to:out
	--numframe = 101
    startframe = getuserprop g "startframe"
    endframe = getuserprop g "endframe"
    if (startframe==undefined) then ( startframe = "auto" )    
    if (endframe==undefined) then ( endframe = "auto" )    
    if (startframe=="auto") then ( startframe = (getFirstKey g) )    
    if (endframe=="auto") then ( endframe = (getLastKey g) )    

    numframe = (endframe - startframe) + 1
	format "<vecframe numframe=\"%\"> \n"  numframe to:out
		for i = startframe to endframe do
		(
      if (g.parent != undefined) then  ( at time i  ( pos = g.pos.controller.value; rot = in coordsys g.parent.transform g.rotation ) )
			else ( at time i   (  pos = g.pos; rot = g.rotation ) )
			format "  <frame px=\"%\" py=\"%\" pz=\"%\"  qx=\"%\" qy=\"%\" qz=\"%\" qw=\"%\"  /> \n"	 pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out						
		)--nexti
	format "</vecframe> \n" to:out
	flush out
	close out
)--savepath


 fn saveAllPath dname  = 
(
  myVec = getVec()
  vecMov = #()
  for g in myVec do 
   (        
     if (g.renderable == false) then
     (   spec =  getuserprop g "spec"
        if (spec == "mover") then
        ( if (getTrajectoryOn g == true) then ( append vecMov g )   )
     )--endif
   )--nextg

   out = openfile  (dname +"pathMover.path") mode:"wt"
   format "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" to:out
    format "<vecpath   numpath=\"%\" > \n" (vecMov.count) to:out
   
   for g in vecMov do
   (
      local endframe
      local startframe
      --numframe = 101
        startframe = getuserprop g "startframe"
        endframe = getuserprop g "endframe"
        if (startframe==undefined) then ( startframe = "auto" )    
        if (endframe==undefined) then ( endframe = "auto" )
        if (startframe=="auto") then ( startframe = (getFirstKey g) )    
        if (endframe=="auto") then ( endframe = (getLastKey g) )    
          
          numframe = (endframe - startframe) + 1
        format "  <vecframe name=\"%\"  numframe=\"%\"> \n" (g.name) numframe to:out
          for i = startframe to endframe do
          (
              

            --at time 0    (  pos = g.pos.controller.value; rot = in coordsys g.parent.transform g.rotation ) 

			if (g.parent != undefined) then 
            ( at time i  ( pos =  g.pos.controller.value;  rot = in coordsys g.parent.transform g.rotation ) )
            else 		
            ( at time i   (  pos = g.pos; rot = g.rotation ) )
            format "    <frame px=\"%\" py=\"%\" pz=\"%\"  qx=\"%\" qy=\"%\" qz=\"%\" qw=\"%\"  /> \n"	 pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out						
          )--nexti
        format "  </vecframe> \n" to:out
     
    )--nextg  
    
    format "</vecpath> \n" to:out
   flush out
   close out
)--savea;;path



 fn saveAllPathBin dname  = 
(
  myVec = getVec()
  vecMov = #()
  for g in myVec do 
   (        
     if (g.renderable == false) then
     (   spec =  getuserprop g "spec"
        if (spec == "mover") then
        ( if (getTrajectoryOn g == true) then ( append vecMov g )   )
     )--endif
   )--nextg


   outfile = fopen (dname+"pathMover.pbin") "wb"     
   out = outfile
  
  
    numpath = vecMov.count
   
  -- rem -- writestr is 32byte per name (max31 chars)
    writeStr out ("xpathvec")  --header 32 bytes
   
   writelong out numpath
   
    for g in vecMov do 
    (
        writeStr out (g.name)
    )
   
   for g in vecMov do
   (
      local endframe
      local startframe
      --numframe = 101
        startframe = getuserprop g "startframe"
        endframe = getuserprop g "endframe"
        
        if (startframe==undefined) then ( startframe = "auto" )    
          if (endframe==undefined) then ( endframe = "auto" )    
        if (startframe=="auto") then ( startframe = (getFirstKey g) )    
        if (endframe=="auto") then ( endframe = (getLastKey g) )    

          numframe = (endframe - startframe) + 1
        
          writelong out numframe 
        
          for i = startframe to endframe do
          (
			if (g.parent != undefined) then 
            ( at time i  ( pos =  g.pos.controller.value;  rot = in coordsys g.parent.transform g.rotation ) )
            else 		
            ( at time i   (  pos = g.pos; rot = g.rotation ) ) 
            writefloat out pos.x 
            writefloat out pos.z 
            writefloat out (-pos.y)             
          )--nexti 

          for i = startframe to endframe do
          (
			if (g.parent != undefined) then 
            ( at time i  ( pos =  g.pos.controller.value;  rot = in coordsys g.parent.transform g.rotation ) )
            else 		
            ( at time i   (  pos = g.pos; rot = g.rotation ) ) 
            writefloat out rot.x 
            writefloat out rot.z 
            writefloat out (-rot.y)             
            writefloat out rot.w 
          )--nexti 
               
    )--nextg  
    
    fflush outfile
    fclose outfile
)--saveallpathbin



  fn doSaveScript dname = 
  (
	  --only save if not already exist
	  /*
     out = openfile  (dname + "game.script") mode:"wt"    format "#game script \n\n" to:out
    format "func \"onmapstart\" \n" to:out
      format "rem on start of map \n" to:out    
      format "endfunc \n\n " to:out       
    flush out
    close out
	  */
    
   myVec = getVec()

	--using saveallpath instead
	/*
	   for g in myVec do 
	   (        
		 if (g.renderable == false) then
		 (   spec =  getuserprop g "spec"
			if (spec == "mover") then
			( if (getTrajectoryOn g == true) then ( savePath g dname )   )
		 )--endif
	   )--nextg
	*/
format "trying to save mover script % \n" myVec.count
 out = openfile  (dname + "mover.script") mode:"wt"
    format "#default mover script -- autogenerated  \n\n" to:out
  
    format "func \"setMover\" \n" to:out
    
  for g in myVec do 
   (   
     
     if (g.renderable == false) then
     (
      spec =  getuserprop g "spec"
      if (spec == "mover") then
      (
         
         type =  getuserprop g "type"
         if (type == undefined) then ( type = "none" )
         
         --format "#[%] type [%] \n\n" g.name type to:out
         
          --pos.controller.value exports incorrect rotation?
          --or maybe that rotation doesnt need the transform?
/*          
         at time 0    (  pos = g.pos.controller.value; rot = g.rotation.controller.value ) 
          format " setframe \"%\" %   % % %   % % % % \n" g.name (0 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out 
         at time 10  (  pos = g.pos.controller.value; rot = g.rotation.controller.value ) 
         format " setframe \"%\" %   % % %   % % % % \n" g.name (10 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out 
*/
              if (g.parent != undefined) then
              (          
                 at time 0    (  pos = g.pos.controller.value; rot = in coordsys g.parent.transform g.rotation ) 
                  format " setframe \"%\" %   % % %   % % % % \n" g.name (0 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out 
                 at time 10  (  pos = g.pos.controller.value; rot = in coordsys g.parent.transform g.rotation ) 
                 format " setframe \"%\" %   % % %   % % % % \n" g.name (10 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out 
              )
              else
              (                  
                 at time 0    (  pos = g.pos.controller.value; rot =  g.rotation ) 
                  format " setframe \"%\" %   % % %   % % % % \n" g.name (0 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out 
                 at time 10  (  pos = g.pos.controller.value; rot = g.rotation ) 
                 format " setframe \"%\" %   % % %   % % % % \n" g.name (10 as integer)  pos.x pos.z (-pos.y)    rot.x rot.z -rot.y rot.w  to:out                           
            )
      
      )--endif2

      --setlink "deco06" "vator01"
      if (g.parent != undefined) then
      (
       format  " setlink \"%\" \"%\" \n" g.name g.parent.name to:out
      )--endif2

     )--enndif
   )--nextg  
   
    format "endfunc \n" to:out

   
    format "\n\n#end of script \n" to:out
   
    flush out
    close out
  )--savescript

  on saveScript pressed do
  ( doSaveScript dirName )
  
  fn doSaveZone dname =
  (
  
    max select none
    --out = openfile  (dirName + "map.zone") mode:"wt"
    out = openfile  (dname + "map.zone") mode:"wt"
    format "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" to:out
    format "<vecsurf> \n" to:out

      myVec = getVec()

      
    for g in myVec do 
    (   
      
      if (g.renderable == false) then
      (
		  
        if (g.parent != undefined) then ( mlink = g.parent.name; )
        else ( mlink = "none";  )

         spec =  getuserprop g "spec"
		
      if (spec == "transp") then ( continue )
		  
		  
         type =  getuserprop g "type"
         extra = getuserprop g "extra"         
         tag =    getuserprop g "tag" 
         wtag =    getuserprop g "wtag" 
         spd =    getuserprop g "speed"         
         cmd =   getuserprop g "cmd"
         trig = getuserprop g "trig"
         hp = getuserprop g "hp"
         armor = getuserprop g "armor"
         calpha = getuserprop g "alpha"
		     matter = getuserprop g "matter"
      
         
         skinName = "none"
          alph = 1.0
       
          if (g.mat != undefined  )  then
          (
                if (classof g.mat == Standardmaterial) then
                (
                       m = g.mat; bmtex =  m.diffusemap;  alph = m.opacity
                       if (bmtex != undefined) then
                       ( if ( classof bmtex == Bitmaptexture) then ( skinName = (getfilenamefile bmtex.filename)  ) ) 
                )
                else if (classof g.material == Multimaterial) then
                (  skinName = "multi"   )
                else ( skinName = "none"   )
          )--endif
          
  
         if (spec !=  undefined) then
         (
        
          if (spec == undefined) then ( spec = "actor" )
          if (type == undefined) then ( type = "none" )
          format " <zone name=\"%\" spec=\"%\"  type=\"%\"  " g.name spec  type to:out
         
          --format " x0=\"%\" y0=\"%\" z0=\"%\"  x1=\"%\" y1=\"%\" z1=\"%\" "  g.min.x g.min.z (-g.max.y)  g.max.x g.max.z (-g.min.y) to:out         
           
          if (mlink != undefined) then ( format " link=\"%\"  "  mlink  to:out )    
          if ( skinName != "none") then ( format " skin=\"%\"  "  skinName  to:out )    
          
           if (tag != undefined) then (  format " tag=\"%\"  " tag to:out )
           else if (wtag != undefined) then (  format " tag=\"%\"  " wtag to:out )

           if (spd != undefined) then (  format " speed=\"%\"  " spd to:out )
           if (hp != undefined) then (  format "hp=\"%\"  " hp to:out )
           if (armor != undefined) then (  format "  armor=\"%\"  " armor to:out )
			 
           if (extra != undefined) then (  format "  extra=\"%\"  " extra to:out )
           if (cmd != undefined) then (  format "  cmd=\"%\"  " cmd to:out )
			 
           if (matter != undefined) then (  format "  matter=\"%\"  " matter to:out )
           
			if (calpha != undefined) then (  format " alpha=\"%\"  " calpha to:out )
 
               rot = g.rotation; pos = g.pos 
              if (classof g == Plane) then
               (
                --min.x  min.y stores monitor size
                  format " x0=\"%\" y0=\"%\" " g.width g.length to:out
                   if (extra == undefined) then (  format "  extra=\"plane\"  "  to:out )
               )
               else if (type == "zone" or spec == "zone") then
               (    
                 --new -- export min max for zones
                hmin = in coordsys world g.min
                hmax = in coordsys world g.max
                   if (type == "obbtest") then   (   hmin = in coordsys local g.min;    hmax = in coordsys local g.max  )                   
                format " x0=\"%\" y0=\"%\" z0=\"%\"  x1=\"%\" y1=\"%\" z1=\"%\" "  hmin.x hmin.z (-hmax.y)  hmax.x hmax.z (-hmin.y) to:out           
               )--endif
       
			   --cannot detect if controller is present
			--if (classof g.visibility != BooleanClass) then
		    --( format " alpha=\"%\" " (g.visibility.controller.value) to:out )
		     
             format " cx=\"%\" cy=\"%\" cz=\"%\"  "  pos.x pos.z (-pos.y)    to:out 
             format " qx=\"%\" qy=\"%\" qz=\"%\"  qw=\"%\" "     rot.x rot.z -rot.y rot.w  to:out  
            format " /> \n " to:out     
          )--endifspec       
     
       )--endifrender
     
    )--nextg
    
    
    vec = #()
    
    for h in helpers do ( append vec h )
    for h in cameras do ( append vec h )
    
    for h in vec do --   for h in helpers do
    (
        
      if (h.parent != undefined) then ( mlink = h.parent.name; )
      else ( mlink = "none";  )
      
      hmin = in coordsys world h.min
      hmax = in coordsys world h.max

      spec = getuserprop h "spec"
      type = getuserprop h "type"
      
      if (type == undefined) then ( type = "none" )
      if (classof h == BoxGizmo) then ( type = "zone" )
      if (spec == undefined) then ( spec = "actor" )
      wname = h.name
      if (classof h == BoxGizmo) then ( wname = "zone" )
      format " <zone name=\"%\" spec=\"%\"  type=\"%\"  " wname spec type  to:out
      if (mlink != undefined) then ( format " link=\"%\"  "  mlink  to:out )    
         trig = getuserprop h "trig"
       if (trig != undefined) then (  format " trig=\"%\"  " trig to:out )
         tag = getuserprop h "tag"
       if (tag != undefined) then (  format " tag=\"%\"  " tag to:out )
      cmd = getuserprop h "cmd"
      if (cmd != undefined) then (  format "  cmd=\"%\"  " cmd to:out )
      extra = getuserprop h "extra"         
       if (extra != undefined) then (  format "  extra=\"%\"  " extra to:out )
       spd = getuserprop  h "speed"         
       if (spd != undefined) then (  format " speed=\"%\"  " spd to:out )
      format " x0=\"%\" y0=\"%\" z0=\"%\"  x1=\"%\" y1=\"%\" z1=\"%\" "  hmin.x hmin.z (-hmax.y)  hmax.x hmax.z (-hmin.y) to:out         
      format " /> \n " to:out         
      
    )--nexth 
    
        for h in lights do 
        (
          pos = in coordsys world  h.pos
          rot = in coordsys world h.rotation;
          rad = 4096
          spec = getuserprop h "spec"
          if (spec == undefined) then ( continue )
          type = getuserprop h "type"
          extra = getuserprop h "extra"
         -- if (h.type == #freeDirect) then ( type = "direct" )
          
      
           format " <zone  " to:out
           format " spec=\"%\" "  spec to:out
           format " type=\"%\" "  type to:out
           format " extra=\"%\" " extra to:out
           format " cx=\"%\" cy=\"%\" cz=\"%\"  "  pos.x pos.z (-pos.y)    to:out 
           format " qx=\"%\" qy=\"%\" qz=\"%\"  qw=\"%\" "     rot.x rot.z -rot.y rot.w  to:out 
           format " rc=\"%\" gc=\"%\" bc=\"%\"   "  (h.color.r/255) (h.color.g/255) (h.color.b/255)  to:out 
           --format " intense=\"%\" "  h.multiplier to:out
          if (h.useFarAtten) then ( rad = h.farAttenEnd )
           format " rad=\"%\" "  rad to:out
          
          format " /> \n " to:out   
        )--nexth
        
     
    format "</vecsurf> \n " to:out 
    flush out
    close out
  )--savezone 
  
   on saveZone pressed do
   ( doSaveZone dirName )

   
   
  fn getRawMatId m =
(
	local bmtex, skinName
	if (classof m == Standardmaterial) then 
	 (
	  bmtex =  m.diffusemap
	   if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
	   ( skinName = (getfilenamefile bmtex.filename)  )
	 )
	 finditem wmatlist skinName
 )--getmatid
 
  
  fn writeRaw out mdl meshid inworld usenormal flip = 
  (
    local m
   
	--at time doesnt seem to work on this 

     m = snapshot mdl
     m.name = uniquename "export"
     converttomesh m
     
     if (flip == true) then
     (
       b = Normalmodifier();    addModifier m b
       b.flip = true 
        converttomesh m
     )--endif 

    
    numface = meshop.getnumfaces m
   
    if  ((meshop.getMapSupport m 1) == false)  then    (  meshop.defaultMapFaces m 1  )
    if  ((meshop.getMapSupport m 2) == false)  then    (  meshop.defaultMapFaces m 2  )
    if  ((meshop.getMapSupport m 0) == false)  then      --vertex color 
    (  meshop.defaultMapFaces m 0  
      i = meshop.getnumverts m;   vec = #{1..i}
      meshop.setVertColor m 0 vec  (color 255 255 255)
    )--endif
   -- if  ((meshop.getMapSupport m -2) == false)  then    (  meshop.defaultMapFaces m -2  ) --vertex alpha 
       
    if  ((meshop.getMapSupport m -2) == false)  then 
    (
        meshop.defaultMapFaces m -2 
       i = meshop.getnumverts m;   vec = #{1..i}
       meshop.setVertColor m 0 vec  (color 128 128 128)        
    )--endif
    
    trans = matrix3 1 --use world coords by default 
    if (inworld == unsupplied or inworld == true) then ( trans = matrix3 1)  else ( trans = m.transform ) 
    if (usenormal == unsupplied) then ( usenormal = true )
  
  hasmat = m.material != undefined
  mult = (classof m.material == multimaterial) 
    
	local fmat
    local wcolwrite 
    wcolwrite = (hasmat == false ) and (inworld) and (usenormal == false) 
    if (w_bakevert == 1) then ( wcolwrite = true )
	
    for i = 1 to  numface do
    (
      f = getface m i
      mf = meshop.getmapface m 1 i 
      mf2 = meshop.getmapface m 2 i 
      mc = meshop.getmapface m 0 i 
      mc2 = meshop.getmapface m -2 i 
      fnorm = getFaceNormal m i
        
      --for this need the materials on the mesh
      --and translate those to actual materials 
      
      fmat = getFaceMatID m i 

		/*
    if (hasmat == false) then ( mat = 0 )     
     else  if (mult) then  ( mat = finditem sceneMaterials m.material[fmat] )
    else ( mat = finditem sceneMaterials m.material  )
    */
	    if (hasmat == false) then ( mat = 0 )     
     else  if (mult) then  ( mat = getRawMatId m.material[fmat] )
    else ( mat = getRawMatId m.material  )
    	
		if (mat == 0 and mult) then
		( format "zeromat %  % \n" fmat  m.material[fmat])
		
		
   -- format "meshid % \n" (meshid) to:out
   -- format "matid % \n" (mat-1)  to:out
      writelong out (mat-1)

      --for untextured ones export the color into the vertex colors
      local wcol, t, wr, wg, wb
       wcol = copy mdl.wirecolor 
       wr = wcol.r / 255.0
       wg = wcol.g / 255.0
       wb= wcol.b / 255.0
      --format "wr wg wb % % % \n" wr wg wb
      -- format "% fnorm % \n" i fnorm
      
      for v = 1 to 3 do
      (
        pos = in coordsys trans  getvert m f[v]
        --norm =  getNormal m f[v]
        uv =  meshop.getmapvert m 1 mf[v]
        uv2 = meshop.getmapvert m 2 mf2[v]
        col = meshop.getmapvert m 0 mc[v]
        cal = meshop.getmapvert m -2 mc2[v]
        norm = (meshop.getfacernormals m i)[v]
        
        writefloat out pos.x;    writefloat out pos.z;    writefloat out (-pos.y)    
        writefloat out uv.x;    writefloat out (1.0 - uv.y)  
        writefloat out uv2.x;    writefloat out (1.0 - uv2.y)
        
        --update  *127  as opengl can use 3 bytes for normal
    --it seems somehow the negative is exported?
    
        
        if (wcolwrite) then
        (
            --todo -- look at the vertex merging in the raw tool
            --rem -- in max z is up
        --    [0.436436,0.872872,0.218218]
          t = abs(norm.x * 0.22 + norm.y * 0.44 + norm.z * 0.87)        
           -- t = 1.0
            t *= 1.25
          if (t < 0.0) then ( t = 0.0 )
          if (t > 1.0) then ( t= 1.0 )
         col.x = wr * t
         col.y = wg * t
         col.z = wb * t
        )--endif
        
    
        if (usenormal) then
        (
         writebyte out ((norm.x * 127) as integer)
         writebyte out ((norm.z * 127) as integer)
         writebyte out (((-norm.y) * 127) as integer)
         writebyte out 0  --unused byte (padding)
        )
        else
        (        
          --vertex color (alpha -- all 3 values are the same)
         writebyte out ((col.x * 255) as integer)
         writebyte out ((col.y * 255) as integer)
         writebyte out ((col.z * 255) as integer)
         writebyte out ((cal.x * 255) as integer)         
        )--endif
    
    --also needs a normal per vertex
      -- format "v % % %  % %  % % \n" pos.x pos.z (-pos.y) uv.x (1.0-uv.y) uv2.x (1.0-uv2.y)  to: out
    
      )--nextv 
    )--nexti 
    
    delete m    
  )--writeraw
  
  fn getNumFace mdl = 
  (
    m = snapshot mdl
      m.name = uniquename "export"
      num = meshop.getnumfaces m
     converttomesh m
    delete m    
    num     
  )--getnumface
  
  


   
  

  fn doSaveBlock dname = 
  (
    max select none
    myVec = getVec()
    if (myVec.count <= 0) then ( return 0 )
      outfile = fopen (dname+"rawBlock.raw") "wb"     
      out = outfile
       
    writelong out 1
    writeStr out "none"
    
      local gid = 0
    local numface = 0
    local nummesh = 0
    local vec
    vec =  #()
    
     for g in myVec do
     (  
        if  (g.renderable == false ) then 
        (
          if (getuserprop g "spec" == "mover") then
          (          
              nob = getuserprop g "noblock" 
           if (nob == undefined or nob == 0) then 
           ( append vec g )
          ) 
		  else 
		  (
            nob = getuserprop g "block" 
		    if (nob == 1) then 
            ( append vec g )
		  )--endifmover
        )--endif
     )--nextg 
     nummesh = vec.count
     format "nummesh % \n" nummesh 
      writelong out nummesh
      for g in vec do
       (      
           spec = getuserprop g "spec"
           if (spec == undefined) then spec = "none"
           
           num = getNumFace g
           writelong out numface 
           writelong out num 
           writestr out spec
           -- format "mesh % % \n" numface num to:out
           numface += num         
     )--nextg
       
     format "numface % \n" numface 
     
        writelong out numface 
   
   for g in vec do
   (
      writeRaw out g gid true true false
     gid += 1
   )--nextg

  fflush outfile
  fclose outfile
  )--saveblock    
  

  on saveBlock pressed do
  (
    doSaveBlock dirName
  )--saveblock 
  
  
  fn doSaveSoup dname =
  (
    max select none
    myVec = getVec()
    if (myVec.count <= 0) then ( return 0 )
     
      outfile = fopen (dname+"rawMap.raw") "wb"     
    -- outfile = openFile (dirName+"rawMap.raw") mode:"wt"
      out = outfile
            
   
	  
	  wmatlist = #()
	  
	--need to collect all from scenematerials first 
	--because multimaterials also can be in scenematerials
   num = sceneMaterials.count
  -- format "numskin % \n" num to:out
   for i = 1 to num do
   (
      m = sceneMaterials[i]
      skinName = "none"
    --if (classof m != Multimaterial) then 
		if (classof m == Standardmaterial) then 
		 (
		  bmtex =  m.diffusemap
		   if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
		   ( skinName = (getfilenamefile bmtex.filename)  )
		  appendIfUnique wmatlist skinName
		 )
		else if (classof m == Multimaterial) then
		 (
			 format "% multimat \n" i
			 local k, nk, sm
			 nk = m.count
			 for k = 1 to nk do
			 (
				sm = m[k]
				  bmtex =  Sm.diffusemap
				  if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
				 ( skinName = (getfilenamefile bmtex.filename)  )
				 appendIfUnique wmatlist skinName
				-- format "% % skin % \n" i  k skinName		
			 )--nextk
			 
		 )--endif
   )--nexti
		
   num = wmatlist.count
   writelong out num 
   for i = 1 to num do
   (
	 skinName = wmatlist[i]
     writeStr out skinName 
   )--nexti
   
    local gid = 0
    local numface = 0
    local nummesh = 0
  
   for g in myVec do
   (  if  (g.renderable) then ( nummesh += 1 ) )
--  format "nummesh % \n" nummesh to:out
   writelong out nummesh
   
    --count faces -- the brute way
     for g in myVec do
   ( 
     if  (g.renderable) then 
     ( 
       spec = getuserprop g "spec"
       if (spec == undefined) then spec = "none"
       
       num = getNumFace g
         writelong out numface 
         writelong out num 
           writestr out spec
       -- format "mesh % % \n" numface num to:out
       numface += num        
     )       
   )

            
     -- export start        
     /*
     writelong out numface        
            */
   --format "numface % \n" numface to:out
     writelong out numface 
   
     for g in myVec do
     (
       if  (g.renderable) then
       (
          /*
          writelong out gid 
          */
     --format "meshid % \n" gid  to:out		   
          writeRaw out g gid true false false 
       )--endif
        
        --todo -- save movers   
       
       gid += 1
     )--nextg

    fflush outfile
    fclose outfile
  -- flush outfile
  -- close outfile
    
  )--savesoup
       
  on saveSoup pressed do
  (
    doSaveSoup dirName
  )--savesoup
       
       
       
       fn getPpos pos uv uv2 vecVert vecUv vecUv2 =
  (
    local i, num  
    num = vecVert.count
    for i = 1 to num do
    (  if (vecVert[i] == pos) then
      (  if (vecUv[i] == uv and vecUv2[i] == uv2) then ( return i ) )
    )
  -1  --return value if not found
  )--getppos  


  fn writeMesh out mdl inworld = 
  (

    local vecVert, vecUv, vecUv2, vecNorm, vecIndex, vecTemp, vecLook
    local vecCol, vecAlpha, col, col2
    local  col, col2
    local mc, mc2
    local m, it, found, i, v
    local pos, norm, uv, uv2, ppos
    local num, numface, numvert
    local trans
    local vecTarg --no longer used (todo - cleanup)
    
    vecVert = #();  vecUv = #();  vecUv2 = #();  vecNorm = #()
    vecIndex = #();  vecLook = #();  vecTemp = #()  
    vecCol = #();   vecAlpha= #()

    format "w_bakedchan % \n" w_bakedchan

    
    m = snapshot mdl
    m.name = uniquename "export"
    converttomesh m

    numface = meshop.getnumfaces m
    numvert = meshop.getnumverts m

    if  ((meshop.getMapSupport m 1) == false)  then    (  meshop.defaultMapFaces m 1  )
    if  ((meshop.getMapSupport m 2) == false)  then    (  meshop.defaultMapFaces m 2  )
    --vertex color is channel 0 (vertex alpha is -1 .. WHAT)
    if  ((meshop.getMapSupport m 0) == false)  then    
    (  meshop.defaultMapFaces m 0  
      i = meshop.getnumverts m;   vec = #{1..i}
      meshop.setVertColor m 0 vec  (color 255 255 255)
    )--endif
    --if  ((meshop.getMapSupport m -2) == false)  then    (  meshop.defaultMapFaces m -2  )
    if  ((meshop.getMapSupport m -2) == false)  then 
    (
        meshop.defaultMapFaces m -2 
       i = meshop.getnumverts m;   vec = #{1..i}
       meshop.setVertColor m 0 vec  (color 128 128 128)        
    )--endif
    
    --also need to build index for just vertices 
    --or just use vecindex and export more than once (?)
    
    it = 1
    found = 0
    
    trans = m.transform
    
    if (inworld != unsupplied) then
    (
      if (inworld == true) then    ( trans = matrix3 1) --world coords
      else ( format "inworld false % " m )
    )
    

    for i = 1 to  numface do
    (
      f = getface m i
      mf = meshop.getmapface m 1 i 
      mf2 = meshop.getmapface m 2 i 
      mc = meshop.getmapface m 0 i 
      mc2 = meshop.getmapface m -2 i 

      for v = 1 to 3 do
      (
        pos = in coordsys trans  getvert m f[v]
    norm =  getNormal m f[v]
        uv = meshop.getmapvert m 1 mf[v]
        uv2 = meshop.getmapvert m 2 mf2[v]
        col = meshop.getmapvert m 0 mc[v]
        col2 = meshop.getmapvert m -2 mc2[v]
        
        if (w_bakedchan > 0) then ( uv = meshop.getmapvert m 2 mf2[v] )
            
        found = 0    
      
      --quick check
    if (w_optSave == 1) then
    (
        ppos = findItem vecVert pos
        if (ppos != 0) then
        (
          ppos = getPpos pos uv uv2 vecVert vecUv vecUv2
          if (ppos > 0) then ( found = 1 )
        )
    )--endif
      
        if (found == 0) then
        (
          append vecVert pos;        append vecUv uv;
          append vecUv2 uv2;      append vecNorm norm
          append vecCol col;        append vecAlpha col2        
          append vecIndex it
          it += 1
        )
        else
        (   append vecIndex ppos  )      
      )--nextv
    )--nexti
    
    delete m

    format " numface %  numVert % \n" numface vecVert.count
    
    writelong out numface
    writelong out  (vecVert.count)
    
    local mmin, mmax, mpos, rad
    
  --  mmin = in coordsys mdl.transform mdl.min
  --  mmax = in coordsys mdl.transform mdl.max
    mmin = in coordsys trans mdl.min
    mmax = in coordsys trans mdl.max
    
    rad = length( mmax-mmin)
    mpos = mmin + (mmax - mmin) * 0.5
    
    --10 float (40 bytes)
    
    writefloat out rad     --used for frustum culling (radius of sphere that this mesh fits in)  
    writefloat out mmin.x;  writefloat out mmin.z;  writefloat out (-mmax.y)
    writefloat out mmax.x;  writefloat out mmax.z;  writefloat out (-mmin.y)
    --offset (need to add this to pivot to be on the center of the model)
    writefloat out mpos.x;  writefloat out mpos.z;  writefloat out (-mpos.y)
    

    --32 bytes reserved  
    if (inworld == true) then ( writelong out 1 ) else ( writelong out 0) --spec
    writelong out 0;  writelong out 0;  writelong out 0;
    writelong out 0;  writelong out 0;  writelong out 0;  writelong out 0
    
    --mdx4 vertex is 32 bytes   normal and color is merged
    

    for i in vecIndex do
    (    writelong out (i - 1) )--nexti

    
    num = vecVert.count
    for v = 1 to num do
    (
      pos = vecVert[v];
      uv = vecUv[v];  uv2 = vecUv2[v]
      col = vecCol[v];  col2 = vecAlpha[v]
    norm = vecNorm[v]
 
    --todo -- convert uv2 to mirror on vertcial
      
      writefloat out pos.x;    writefloat out pos.z;    writefloat out (-pos.y)    
      writefloat out uv.x;    writefloat out (1.0 - uv.y)  
      writefloat out uv2.x;    writefloat out (1.0 - uv2.y)
	--vertex color (alpha -- all 3 values are the same)
	  writebyte out ((col.x * 255) as integer)
	  writebyte out ((col.y * 255) as integer)
	  writebyte out ((col.z * 255) as integer)
	  writebyte out ((col2.x * 255) as integer)       
    
  --update  *127  as opengl can use 3 bytes for normal
--    writebyte out ((norm.x * 127) as integer)
  --  writebyte out ((norm.z * 127) as integer)
   -- writebyte out (((-norm.y) * 127) as integer)
   -- writebyte out 0  --unused byte (padding)
      
    )--nextv
  )--writemesh
  
   /*
  on saveMover pressed do
  (  
   myVec = getVec()
   if (myVec.count <= 0) then ( return 0 )
   
    for g in myVec do
    (  
      if  (g.renderable == false) then 
      ( 
        if (spec == undefined or spec == "deco" or spec == "mover") then
        (  
           
          w_optSave = 1
            outfile = fopen (dirName+g.name+".mdx4") "wb"     
            sleep(0.1)
              out = outfile
               writeMesh out g false
           fflush outfile
          fclose outfile     
           
         )--endif2 
      )--endif
    )--nextg
     
  )--savemover
  */
  
  --write movers into raw 
  --(todo also need to write a .bat file to conver them all)

 fn doSaveMover dname mapName =
  (  
      
    saveAllPathBin  dname
      
      --todo -- save movers with the other function
      --into a single large file 
      
   max select none
    myVec = getVec()
   if (myVec.count <= 0) then ( return 0 )
   
    for g in myVec do
    (  
      if  (g.renderable == false) then 
      ( 
       spec =  getuserprop g "spec"
        if (spec == undefined or spec == "deco" or spec == "mover") then
        (  
          sleep(0.1)

            --outfile = fopen (dirName+g.name+".mdx4") "wb"     
           outfile = fopen (dname+g.name+".raw") "wb"     
           out = outfile

        

			/*  
			num = sceneMaterials.count
          writelong out num 
           for i = 1 to num do
           (
              m = sceneMaterials[i]
              skinName = "none"
              if (classof m == Standardmaterial) then 
               (
                bmtex =  m.diffusemap
                 if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
                 ( skinName = (getfilenamefile bmtex.filename)  )
               )
             writeStr out skinName 
           )--nexti
		   
		   */
		   
		     num = sceneMaterials.count
			  -- format "numskin % \n" num to:out
			   for i = 1 to num do
			   (
				  m = sceneMaterials[i]
				  skinName = "none"
				--if (classof m != Multimaterial) then 
					if (classof m == Standardmaterial) then 
					 (
					  bmtex =  m.diffusemap
					   if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
					   ( skinName = (getfilenamefile bmtex.filename)  )
					  appendIfUnique wmatlist skinName
					 )
					else if (classof m == Multimaterial) then
					 (
						 format "% multimat \n" i
						 local k, nk, sm
						 nk = m.count
						 for k = 1 to nk do
						 (
							sm = m[k]
							  bmtex =  Sm.diffusemap
							  if ( bmtex != undefined and  classof bmtex == Bitmaptexture) then
							 ( skinName = (getfilenamefile bmtex.filename)  )
							 appendIfUnique wmatlist skinName
							-- format "% % skin % \n" i  k skinName		
						 )--nextk
						 
					 )--endif
			   )--nexti
					
			   num = wmatlist.count
			   writelong out num 
			   for i = 1 to num do
			   (
				 skinName = wmatlist[i]
				 writeStr out skinName 
			   )--nexti
					   
		   
		   
              
            writelong out 1 --nummesh
         
            num = getNumFace g
            writelong out 0   --start
            writelong out num  --numface
            writeStr out "mover"  --spec
            
            writelong out num --numface
            --need to write them locally 

            if (g.material == undefined) then ( w_bakevert = 1 )
            
              --writeRaw out g 1 false true false
              writeRaw out g 1 false false false
            
            w_bakevert = 0 
              
           --    writeMesh out g false
           fflush outfile
          fclose outfile     
           
         )--endif2 
      )--endif
    )--nextg
     
     --need to save a batch file
     
    /*
  out = openfile  (dname + "compmover.bat") mode:"wt"
      for g in myVec do
      (  
        if  (g.renderable == false) then 
        (  
      spec =  getuserprop g "spec"
      if (spec == undefined or spec == "deco" or spec == "mover") then
      ( format "raw.exe % \n" g.name to:out )
        )--endif
      )--nextg 
      flush out
      close out
    */
    
    /*
    a = getnodebyname "mapname"
    if (a != undefined and (classof a) == text) then
    ( mapName = a.text )
    */
    
  --todo -- remove all spaces and enters from mapname .. somehow    
  out = openfile  (dname + "compmoverx.bat") mode:"wt"
  format "mkdir % \n" mapName  to:out 
  format "raw.exe \n"  to:out 
  format "qmap.exe \n" to:out
      
   --edgemesh is no longer required
   --even though it was a good idea at the time 
      --format "genEdge.exe \n" to:out 
      --format "move edgeMesh.mdx4 %/edgeMesh.mdx4 \n" mapName to:out
--due to the copy command being fucked its used in a tricky way to have two files
  format "copy map.mdx4 mapc.mdx4 \n" to:out 
  format "move mapc.mdx4 %/map.mdx4 \n" mapName  to:out 
  format "move map.zone %/map.zone \n" mapName  to:out 
  format "move map.surf %/map.surf \n" mapName  to:out 
  format "move map.script %/map.script \n" mapName  to:out 
  --format "move game.script %/game.script \n" mapName  to:out 
  --format "move light.script %/light.script \n" mapName  to:out 
  format "copy light.script lightc.script \n"  to:out 
  format "move lightc.script %/light.script \n" mapName  to:out 
  format "raw.exe  rawBlock \n"   to:out 
  --format "raw.exe  rawTransp map \n"  to:out  --gen surface for this
  --format "move rawTransp.mdx4 %/rawTransp.mdx4 \n" mapName  to:out 
  --format "move rawTransp.surf %/rawTransp.surf \n" mapName  to:out 


        local mvec = #()

        for g in myVec do
      (  
        if  (g.renderable == false) then 
        (  
          spec =  getuserprop g "spec"
          if (spec == undefined or spec == "deco" or spec == "mover") then
          ( 
             append mvec g       
          )--endif2
        )--endif
      )--nextg 
    
            for g in mvec do
            (
                format "raw.exe % \n" g.name to:out 
                --format "move %.mdx4 %/%.mdx4 \n" g.name mapName g.name  to:out 
                format "move %.skin %/%.skin \n" g.name mapName g.name  to:out             
            ) --nextg   
      
            format "compvec4.exe \n" to:out
            format "move out.mdv4 %/moverData.mdv4 \n" mapName to:out
            
            format "move pathMover.pbin %/pathMover.pbin \n" mapName to:out
			
			
			--move these for the lightmap build
			format "move rawBlock.mdx4 %/rawBlock.mdx4 \n" mapName to:out
			format "move rawUnlit.mdx4 %/rawUnlit.mdx4 \n" mapName to:out
            
			--using command line to merge skins together into one script file
			format "cd % \n" mapName to:out
			format "copy " to:out			
			local mfirst = 1
			--rem: max 8192 chars for command line
            for i = 1 to mvec.count do
            (
				g = mvec[i]
				--can only copy existing materials
				if (classof g.material != Multimaterial)	then (continue)

				if (mfirst == 0) then 
				(	format "+" g.name to:out )

				format "%.skin"  g.name to:out 
				
				mfirst = 0
				
			)--nexti
			format " mover.skin \n"  to:out
			
			
		    for g in mvec do
            (
				if (classof g.material != Multimaterial)	then (continue)
			  format "del %.skin \n" g.name to:out
			)
		
				
			--format "PAUSE \n" to:out
			
			
      flush out
      close out            

     out = openfile  (dirName + "meshList.script") mode:"wt"
            for g in mvec do
            (
                format "ADD % \n" g.name to:out
            )--next

      flush out
      close out
        
  )--savemover
  
  

  on saveMover pressed do
  (
   a = getnodebyname "mapname"
    if (a != undefined and (classof a) == text) then
    ( mapName = a.text )

    doSaveMover dirName  mapName  
  )--savemover
  
  
  
  
 fn getBulkMesh arr  =
  (
    local emesh,c, i, num ,obj
      num = arr.count
        emesh = snapshot arr[1]
	     converttomesh emesh
     for i = 2 to num do
      (
        obj = arr[i]
			  c = copy obj
              converttomesh c
              resetxform c
              meshop.attach emesh c attachMat:#IDToMat 
        )--next obj
        
    emesh.backFaceCull = true
        
    emesh
  )--getbulkmesh end
  
  
  
  --for test movers -- writes with normal 
  fn writeMeshTest out mdl inworld = 
  (

    local vecVert, vecUv, vecUv2, vecNorm, vecIndex, vecTemp, vecLook
    local vecCol, vecAlpha, col, col2
    local  col, col2
    local mc, mc2
    local m, it, found, i, v
    local pos, norm, uv, uv2, ppos
    local num, numface, numvert
    local trans
    local vecTarg --no longer used (todo - cleanup)
    
    vecVert = #();  vecUv = #();  vecUv2 = #();  vecNorm = #()
    vecIndex = #();  vecLook = #();  vecTemp = #()  
    vecCol = #();   vecAlpha= #()

    format "w_bakedchan % \n" w_bakedchan

    
    m = snapshot mdl
    m.name = uniquename "export"
    converttomesh m

    numface = meshop.getnumfaces m
    numvert = meshop.getnumverts m

    if  ((meshop.getMapSupport m 1) == false)  then    (  meshop.defaultMapFaces m 1  )
    if  ((meshop.getMapSupport m 2) == false)  then    (  meshop.defaultMapFaces m 2  )
    --vertex color is channel 0 (vertex alpha is -1 .. WHAT)
    
    if  ((meshop.getMapSupport m 0) == false)  then    
    ( 
     meshop.defaultMapFaces m 0  
      i = meshop.getnumverts m;   vec = #{1..i}
      meshop.setVertColor m 0 vec  (color 255 255 255)
    )--endif
    
    if  ((meshop.getMapSupport m -2) == false)  then 
    (
        meshop.defaultMapFaces m -2 
       i = meshop.getnumverts m;   vec = #{1..i}
       meshop.setVertColor m 0 vec  (color 128 128 128)        
    )--endif

    --also need to build index for just vertices 
    --or just use vecindex and export more than once (?)
    
    it = 1
    found = 0
    
    trans = m.transform
    
    if (inworld != unsupplied) then
    (
      if (inworld == true) then    ( trans = matrix3 1) --world coords
      else ( format "inworld false % " m )
    )
    

    for i = 1 to  numface do
    (
      f = getface m i
      mf = meshop.getmapface m 1 i 
      mf2 = meshop.getmapface m 2 i 
      mc = meshop.getmapface m 0 i 
      mc2 = meshop.getmapface m -2 i 

      for v = 1 to 3 do
      (
        pos = in coordsys trans  getvert m f[v]
       --  norm =  getNormal m f[v]
        uv = meshop.getmapvert m 1 mf[v]
        uv2 = meshop.getmapvert m 2 mf2[v]
        col = meshop.getmapvert m 0 mc[v]
        col2 = meshop.getmapvert m -2 mc2[v]
	    norm = (meshop.getfacernormals m i)[v]
        
        if (w_bakedchan > 0) then ( uv = meshop.getmapvert m 2 mf2[v] )
            
        found = 0    
      
      --quick check
    if (w_optSave == 1) then
    (
        ppos = findItem vecVert pos
        if (ppos != 0) then
        (
          ppos = getPpos pos uv uv2 vecVert vecUv vecUv2
          if (ppos > 0) then ( found = 1 )
        )
    )--endif
      
        if (found == 0) then
        (
          append vecVert pos;        append vecUv uv;
          append vecUv2 uv2;      append vecNorm norm
          append vecCol col;        append vecAlpha col2        
          append vecIndex it
          it += 1
        )
        else
        (   append vecIndex ppos  )      
      )--nextv
    )--nexti
    
    delete m

    format " numface %  numVert % \n" numface vecVert.count
    
    writelong out numface
    writelong out  (vecVert.count)
    
    local mmin, mmax, mpos, rad
    
  --  mmin = in coordsys mdl.transform mdl.min
  --  mmax = in coordsys mdl.transform mdl.max
    mmin = in coordsys trans mdl.min
    mmax = in coordsys trans mdl.max
    
    rad = length( mmax-mmin)
    mpos = mmin + (mmax - mmin) * 0.5
    
    --10 float (40 bytes)
    
    writefloat out rad     --used for frustum culling (radius of sphere that this mesh fits in)  
    writefloat out mmin.x;  writefloat out mmin.z;  writefloat out (-mmax.y)
    writefloat out mmax.x;  writefloat out mmax.z;  writefloat out (-mmin.y)
    --offset (need to add this to pivot to be on the center of the model)
    writefloat out mpos.x;  writefloat out mpos.z;  writefloat out (-mpos.y)
    

    --32 bytes reserved  
    if (inworld == true) then ( writelong out 1 ) else ( writelong out 0) --spec
    writelong out 0;  writelong out 0;  writelong out 0;
    writelong out 0;  writelong out 0;  writelong out 0;  writelong out 0
    
    --mdx4 vertex is 32 bytes   normal and color is merged
    

    for i in vecIndex do
    (    writelong out (i - 1) )--nexti

    
    num = vecVert.count
    for v = 1 to num do
    (
      pos = vecVert[v];
      uv = vecUv[v];  uv2 = vecUv2[v]
      col = vecCol[v];  col2 = vecAlpha[v]
    norm = vecNorm[v]
 
    --todo -- convert uv2 to mirror on vertcial
      
      writefloat out pos.x;    writefloat out pos.z;    writefloat out (-pos.y)    
      writefloat out uv.x;    writefloat out (1.0 - uv.y)  
      writefloat out uv2.x;    writefloat out (1.0 - uv2.y)
	--vertex color (alpha -- all 3 values are the same)
	 -- writebyte out ((col.x * 255) as integer)
	 -- writebyte out ((col.y * 255) as integer)
	 -- writebyte out ((col.z * 255) as integer)
	 -- writebyte out ((col2.x * 255) as integer)       
    
  --update  *127  as opengl can use 3 bytes for normal
     writebyte out ((norm.x * 127) as integer)
     writebyte out ((norm.z * 127) as integer)
     writebyte out (((-norm.y) * 127) as integer)
     writebyte out 0  --unused byte (padding)
      
    )--nextv
  )--writemeshtest

  
  fn saveMoverTest dname = 
  (  
   myVec = getVec()
   if (myVec.count <= 0) then ( return 0 )
   
    for g in myVec do
    (  
      if  (g.renderable == false) then 
      ( 
       spec =  getuserprop g "spec"
        if (spec == undefined or spec == "deco" or spec == "mover") then
        (  
           
          w_optSave = 0
            outfile = fopen (dname+g.name+".mdx4") "wb"     
            sleep(0.1)
              out = outfile
			--these can be saved without optimising them (write every tri)
			--if it becomes too slow
               --writeMesh out g false
               writeMeshTest out g false
           fflush outfile
          fclose outfile     
           
         )--endif2 
      )--endif
    )--nextg
     
  )--savemover
  
  --saveallmover
  fn saveMoverOneFile dname = 
  (  
   myVec = getVec()
   if (myVec.count <= 0) then ( return 0 )
   local tempVec
   tempVec = #() 
   
    for g in myVec do
    (  
      if  (g.renderable == false) then 
      ( 
       spec =  getuserprop g "spec"
        if (spec == undefined or spec == "deco" or spec == "mover") then
        (  
           append tempVec g           
         )--endif2 
      )--endif
    )--nextg
  
     -- if (tempVec.count == 0) then ( return 0; )
  
    w_optSave = 0
    outfile = fopen (dname+"moverData.mdv4") "wb"     
      out = outfile

        -- rem -- writestr is 32byte per name (max31 chars)
          writeStr out ("mdx4vec")  --header 32 bytes
          writelong out (tempVec.count)
          for g in tempVec do 
          (
              writeStr out (g.name)
          )
          for g in tempVec do 
          (
               --writeMesh out g false
               writeMeshTest out g false
          )
     fflush outfile
    fclose outfile     
     
  )--savemoverasone

--full without texture (no longer needed?)
on saveTest pressed do
(
	
  sliderTime = 0  --fix for export (at time 0 doesnt work)
  max select none
  myVec = getVec()
  if (myVec.count <= 0) then ( return 0 )
  local vecBulk = #()
   for g in myVec do
   ( 
     if  (g.renderable) then 
     ( 
        append vecBulk g 
     )--endif       
   )--nextg
   makeDir @"d:\max2\raw\map_testmap\" all:false

   doSaveZone "d:/max2/raw/map_testmap/"

   --saveMoverTest "d:/max2/raw/map_testmap/"
   
   saveMoverOneFile "d:/max2/raw/map_testmap/"
   --saveAllPath "d:/max2/raw/map_testmap/"
   
   saveAllPathBin "d:/max2/raw/map_testmap/"
   
   doSaveScript "d:/max2/raw/map_testmap/"
   doSaveLight "d:/max2/raw/map_testmap/" 128

   max select none
   em = getBulkMesh vecBulk
    outfile = fopen ("d:/max2/raw/map_testmap/map.mdx4") "wb"     
	  w_optSave = 0
       writeMesh outfile em true
	 fflush outfile
	 fclose outfile
	delete em  	
)--savetest 

-- full without lightmap 
 on saveBig pressed do
(
  sliderTime = 0  --fix for export (at time 0 doesnt work)
  max select none
    
	--remove mover.skin
	  DOSCommand  "del d:\\max2\\raw\\map_testmap\\mover.skin"  
	
    --bake vertex colors into soup 
    w_bakevert = 1

   makeDir @"d:\max2\raw\map_testmap\" all:false

   doSaveSoup "d:/max2/raw/"
   doSaveZone "d:/max2/raw/"

    w_bakevert = 0
    
   doSaveMover "d:/max2/raw/" "map_testmap"

   --saveMoverTest "d:/max2/raw/map_testmap/"
   
   --saveMoverOneFile "d:/max2/raw/map_testmap/"
   --saveAllPath "d:/max2/raw/map_testmap/"
   
   --saveAllPathBin "d:/max2/raw/map_testmap/"
   
   doSaveScript "d:/max2/raw/"
   doSaveScript "d:/max2/raw/map_testmap/"
   doSaveLight "d:/max2/raw/" 256

   doSaveBlock  "d:/max2/raw/" 
    
   ShellLaunch "d:\\max2\\raw\\compmoverx.bat"  ""      

--remove lightmap
  DOSCommand  "del d:\\max2\\raw\\map_testmap\\lmap.png"  
  
)--savebig 

-- full with lightmap 
 on saveBigx pressed do
(
  sliderTime = 0  --fix for export (at time 0 doesnt work)
  max select none
 setCommandPanelTaskMode mode:#create
	
 --remove mover.skin
  DOSCommand  "del d:\\max2\\raw\\map_testmap\\mover.skin"  

	
  --make uv for testlightmap
  local myVel
  myVec = getLightVec()
  makeLightUv 512 myVec  
	

   makeDir @"d:\max2\raw\map_testmap\" all:false

   doSaveSoup "d:/max2/raw/"
   doSaveZone "d:/max2/raw/"

   doSaveMover "d:/max2/raw/" "map_testmap"

   --saveMoverTest "d:/max2/raw/map_testmap/"
   
   --saveMoverOneFile "d:/max2/raw/map_testmap/"
   --saveAllPath "d:/max2/raw/map_testmap/"
   
   --saveAllPathBin "d:/max2/raw/map_testmap/"
   
   doSaveScript "d:/max2/raw/"
   doSaveScript "d:/max2/raw/map_testmap/"
   doSaveLight "d:/max2/raw/" 512

   doSaveBlock  "d:/max2/raw/" 
    
   ShellLaunch "d:\\max2\\raw\\compmoverx.bat"  ""      

   ShellLaunch "d:\\max2\\raw\\map_testmap\\quickLmap.bat"  ""      
	
	--remove lightuv modifier because it was distracting
	removeLightUv myVec
)--savebig 


)--rawmap



Rollout xlightRollx "Light tool"
(
  
  
fn justUnwrap msize =
(
  local myVel
  myVec = getLightVec()
  makeLightUv msize myVec  
)--justunwrap

	fn makeLight =
	(
	 a = omnilight()
	 setuserprop a "fixed" 1
		a.farAttenEnd = 4096 
		a.useFarAtten = true
		--a.showFarAtten = true --shown anyway selected 
		a.lightAffectsShadow = true
		a.baseObject.castShadows = true
		a.shadowMultiplier = 0.75
		a.pos.z = 96

		 a.name = uniquename "light"
	 select a
        a
	)--makelight

	fn makeSunLight =
	(
	 a = directionalLight()
	 setuserprop a "fixed" 1
		a.lightAffectsShadow = true
		a.baseObject.castShadows = true
		a.shadowMultiplier = 0.75
		
		a.pos.z = 96
		
		 a.name = uniquename "sun"
        
     	 setuserprop a "spec" "sun"
     	 setuserprop a "type" "lensflare"
         setuserprop a "extra" "zflare"

        
	 select a
        a
	)--makelight

 group "Size"
(
  radiobuttons radioSize labels:#("128","256","512","1024","2048","4096") default:3
)--unwrap

button btnUnwrap "JustUnwrap"  across:4
button btnFixLight "Fix All Lights"

button btnHideFar "Hide far atten" 
button btnShowFar "Show far atten"


button btnSunLight "Make Sun" across:3
button btnFlare "Make Flare" 
button btnLensFlare "Make LensFlare" 

button btnLight "Make Light" across:3
button btnSmLight "Small Light" 
button btnSm3Light "Smaller Light"

button btnRedLight "Red Light" across:3
button btnGreenLight "Green Light" 
button btnBlueLight "Blue Light" 

on btnRedLight pressed do
( a = makeLight(); a.farAttenEnd = 2048
  a.color.r = 245; a.color.g = 30; a.color.b = 30 )

on btnGreenLight pressed do
( a = makeLight(); a.farAttenEnd = 2048
  a.color.r = 30; a.color.g = 245; a.color.b = 30 )

on btnBlueLight pressed do
( a = makeLight(); a.farAttenEnd = 2048
  a.color.r = 30; a.color.g = 30; a.color.b =245 )

on btnSmLight pressed do
( a = makeLight(); a.farAttenEnd = 2048 )

on btnSm3Light pressed do
( a = makeLight(); a.farAttenEnd = 1024 )

fn hideFarAttn =
(
   for g in lights do
   (  g.showFarAtten= false  )       
)--hidefar

fn showFarAttn =
(
   for g in lights do
   (  g.showFarAtten= true )       
)--hidefar


on btnHideFar pressed do
(  hideFarAttn()  )

on btnShowFar pressed do
(  showFarAttn()  )

on btnFlare pressed do
(  
    a = makeLight() 
    setuserprop a "spec" "light"
    setuserprop a "type" "flare"
    setuserprop a "extra" "zflare" -- "wspark"
     a.name = uniquename "flare"

)--btnflare

on btnLensFlare pressed do
(  
    a = makeLight() 
    setuserprop a "spec" "light"
    setuserprop a "type" "lensflare"
    setuserprop a "extra" "zflare" -- "wspark"
     a.name = uniquename "lensflare"

)--btnflarex

on btnLight pressed do
( makeLight() )

on btnSunLight pressed do
( makeSunLight() )

on btnUnwrap pressed do
(
  max select none
  local m
  m = ( 2 ^ (6+radioSize.state) )
  justUnwrap m
  max select none
)--btnUnwrap
  
 on btnFixLight pressed do
  (
    for a in lights do
    (
      if (getuserprop a "fixed" == undefined) then
      ( 
        setuserprop a "fixed" 1
        
        a.farAttenEnd = 1024 
        a.useFarAtten = true
        a.showFarAtten = true
    
        a.baseObject.castShadows = true
        --a.castShadows = true
      )--endif
      a.lightAffectsShadow = true
      if (a.shadowMultiplier == 1.0) then
      ( a.shadowMultiplier = 0.75 )  
    )--next a      
  )--fixlight
  
  
  
)--lightrollx
  

Rollout propToolRollx "UserDef" 
(
  edittext oname bold:true 
--  edittext etext "Userprop:" fieldWidth:316 height:64 labelOnTop:true
  edittext etext  fieldWidth:316 height:64 labelOnTop:true
  checkbox crend "Renderable" across:2
  checkbox cshad "Cast Shadow"
  
  fn updateRoll =
  (
    oname.text = ""
    if (selection.count == 1) then
    (
      etext.text =  getuserPropBuffer selection[1]
      oname.text = selection[1].name
    crend.checked = selection[1].renderable
    cshad.checked = selection[1].castShadows
    )
    if selection.count > 1 then etext.text = "Multiple Objects Selected"
    if selection.count == 0 then etext.text = "No Selection"
  )
  
 on crend changed val do 
 (if (selection.count == 1) then(  selection[1].renderable = val ))

 on cshad changed val do 
 (if (selection.count == 1) then(  selection[1].castShadows = val ))

  on oname entered txt do
  ( if (selection.count == 1) then ( selection[1].name =  oname.text)   )
  
  --maybe use entered instead
  on etext changed txt do
  ( if (selection.count == 1) then (setUserPropBuffer selection[1] etext.text )  )

  on propToolRollx open do 
  ( callbacks.addScript #selectionSetChanged "propToolRollx.updateRoll()" id:#selchangid )

  on propToolRollx oktoclose do
  ( callbacks.removeScripts #selectionSetChanged id:#selchangid )

)--rolloutx


--include "rawsoup10_actor.ms"
filein "rawsoup10_actor.ms"

Rollout miscToolRollx "Actor Mover Misc " 
(
    
    --move these somewhere else 
    /*
    group "grid"
    (
	  button btnSetGrid "Set grid to use 16" across:2
	  button btnMapName "Make mapname"
	)
    
	on btnMapName pressed do
	(
	 a = getnodebyname "mapname"
		if (a== undefined) then
		(
		  a = text()
          a.name = "mapname"
		  a.text = "map_newmap"
          rotate a (eulerangles 90 0 0)			
		)
		select a
	)--btnmapname
	
	on btnSetGrid pressed do
	(
		setgridspacing 16
		setgridmajorlines 8
	)--btnsetgrid
*/
    

    
    /*
  --screen
  	 button btnScreen "Make Screen" across:3
	 button btnKeypad "Make Keypad"
 	 button btnScrButton "Make Button"
    */

  group "actor"
  (
	button btnActAll "base" across:6
	button btnActSpec "spec"
	button btnActMonst "monst"
	button btnActItem "item"
	button btnActPower "power"
	button btnActScreen "screen"
	  
    listbox actList  height:6   items:(getActList()) across:2
    button btnMakeAct "MAKE"
    button btnSetExtra "setextra"
	button btnFrontCam "frontofcam" across:4
    button btnClamp "Clamp sel" 
	button btnStick "Stickwall" 
    button btnStickInv "invStickwall"
   ) 
   
   on btnActAll pressed do    ( actmode="actor"; actList.items = getActList(); actList.selection = 1 )
   on btnActSpec pressed do   ( actmode="actor";  actList.items = getAct_Spec(); actList.selection = 1 )
   on btnActMonst pressed do  ( actmode="monster";  actList.items = getAct_Monst(); actList.selection = 1 )
   on btnActItem pressed do   (  actmode="item";  actList.items = getAct_Item(); actList.selection = 1 )
   on btnActScreen pressed do (  actmode="screen";  actList.items = getAct_Screen(); actList.selection = 1 )
   on btnActPower pressed do  (  actmode="power";  actList.items = getAct_Power(); actList.selection = 1 )
  
   group "mover"
   (
	   
	button btnGrpAll "all" across:7
	button btnGrpBreak "break"
	button btnGrpPath "path"
	button btnGrpZone "zone"
	button btnGrpDoor "door"
	button btnGrpTrig "trig"
	button btnGrpMisc "misc"
	   
	 listbox moveList height:6  items:(getMoveList())  across:2   
    button btnSetMove "SET"   

    button btnSetEnd "Set endfr" across: 3
    button btnSetStart "Set startfr"
    button btnDestFin "Destpath explode"
   )

  group "light"
  (   
    button btnNoBlock "noblock" across:2
    button btnBlock     "block light" 
  )
  
   on btnGrpAll pressed do ( moveList.items = getMoveList(); movelist.selection = 1 )
   on btnGrpBreak pressed do ( moveList.items = getMover_Break(); movelist.selection = 1 )
   on btnGrpPath pressed do ( moveList.items = getMover_Path(); movelist.selection = 1 )
   on btnGrpZone pressed do ( moveList.items = getMover_Zone(); movelist.selection = 1 )
   on btnGrpDoor pressed do ( moveList.items = getMover_Door(); movelist.selection = 1 )
   on btnGrpTrig pressed do ( moveList.items = getMover_Trig(); movelist.selection = 1 )
   on btnGrpMisc pressed do ( moveList.items = getMover_Misc(); movelist.selection = 1 )

   on btnDestFin pressed do 
   (
      addExtraToSel "exfin"
      reselect()
   )--noblock
   
   
   on btnNoBlock pressed do 
   (
      for g in selection do
      (
        if (getuserprop g "spec")=="mover" then
        (    setuserprop g "noblock" 1     )
        else      (     setuserprop g "block" 0     )        
      )--nextg       
      reselect()
   )--noblock
   
   on btnBlock pressed do 
   (
      for g in selection do
      (
        if (getuserprop g "spec")=="mover" then
        (    setuserprop g "noblock" 0     )
        else      (     setuserprop g "block" 1     )        
      )--nextg       
      reselect()
   )--block
   
   
   
   	fn alignObjGround a =
	(
		local  m, vec, k
		local h
        local p
        p = in coordsys world a.pos
        h = a.pos.z - a.min.z
        
		m = ray p [0,0,-1]
		m.pos.z += h
		vec = intersectRayScene  m
		k = (copy p.z) - 2048
		if (vec.count > 0) then 
		(
			for v in vec do
			(
                if (v[1] != a) then
                (
                -- format "a:[%] \n" a
				-- format "v1:[%]-[%] \n" v[1] v[2]
				 if (k < v[2].pos.z) then ( k = v[2].pos.z)
                )
			)--nextv
			a.pos.z = k  + h
			format "height found [%]  [%] \n" k a.pos.z

		)--endif
		
	)--alignobj
    

   on btnClamp pressed do
   (
     a = selection[1]
       if (a != undefined) then 
     (  alignObjGround a )
    )--btnclamp
	
   on btnFrontCam pressed do
   (
     a = selection[1]
       if (a != undefined) then 
     (  placeFrontCam a 1024 )
    )--btnclamp
	
	
	fn alignObjWall a inv minstick =
	(
		local  m, vec, k
		local h
        local p
		local d
		local rdirx, rdir
        p = in coordsys world a.pos   
	    --rdirx = (copy a.dir) --* -1
		--rdir = point3 rdirx.x rdirx.z rdirx.y
		rdir = point3 (a.transform[2][1]) (a.transform[2][2]) (a.transform[2][3])
		if (inv == true) then ( rdir *= -1 )
		m = ray p rdir
		format " ray % % \n" p rdir
		vec = intersectRayScene  m
		k = 9000
		format "count % \n" vec.count
		if (vec.count > 0) then 
		(
			for v in vec do
			(
                if (v[1] != a) then
                (
					d = distance v[2].pos  a.pos
				   format "a:[%] d:[%] \n" a d
				
					if (d < k ) then ( k = copy d  )
                -- format "a:[%] \n" a
				-- format "v1:[%]-[%] \n" v[1] v[2]
				 --if (k < v[2].pos.z) then ( k = v[2].pos.z)
                )
			)--nextv
			--a.pos.z = k  + h
			format "dist found [%] \n" k 
			if (k< 9000) then ( k-=minstick; a.pos += rdir * k )

		)--endif
		
	)--alignobjwall
	
  on btnStick pressed do
   (
     a = selection[1]
       if (a != undefined) then 
     (  alignObjWall a false 1)
    )--btnclamp
	
  on btnStickInv pressed do
   (
     a = selection[1]
       if (a != undefined) then 
     (  alignObjWall a true 1)
    )--btnclamp
  
    
    on btnSetEnd pressed do
    (
      a = selection[1]
      if (a!= undefined) then
      (
        local k
        k = getLastKey a
        setuserprop a "endframe" k
        select a
      )--endif       
    )--setend
    
    
    on btnSetStart pressed do
    (
      a = selection[1]
      if (a!= undefined) then
      (
        local k
        k = getFirstKey a
        setuserprop a "startframe" k
        select a
      )--endif       
    )--setstart
    
	
  on btnSetExtra pressed do
  (
     a = selection[1]
	  if (a != undefined) then
	  (
         local actname
        actname =   actList.selected
		  setuserprop a "extra" actname
		select a
	  )
  )---setextra
		
    
   on btnMakeAct pressed do
   (
       local str
       local actname
       local notfound
       actname =   actList.selected
       notfound = false
        str = "make_" + actname + "()"
        try ( execute str  ) catch   ( notfound=true  )       
        if (notfound) then
        (
          m = undefined 
          if (actmode == "item") then ( m = make_pickup_box() )
          if (actmode == "power") then ( m = make_generic() )
          
          if (m == undefined) then ( m = makeMonster() )
            m.name = uniquename actname
             setuserprop m "spec" actmode
             setuserprop m "type"  actname --"monster" --actname
            select m
        )--endif
    )--makeact
    
    on btnSetMove pressed do
    (
       local str
       local movname
       local notfound
       movname =   moveList.selected
       notfound = false
        str = "set_" + movname + "()"
        try ( execute str  ) catch   ( notfound=true  )       
        if (notfound) then 
        ( 
            vec = selection
            for g in vec do
            (
              if (iskindof g geometryclass) then
              (
                setuserprop g "spec" "mover"
                setuserprop g "type" movname
                g.name = uniquename movname
                g.backfacecull = true
                g.renderable = false        
              )--endif
            )--nextg         
        )--endif
        if (selection.count == 1) then
        (
           a = selection[1]
           select a
        )
    )--setmove
    
    

  
  

  on btnTransp pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "transp"
        setuserprop g "type" "transp"
        g.backfacecull = true
        g.renderable = false  
        g.name = uniquename "transp"
        g.wirecolor = color 128 255 128
        g.visibility = bezier_float() 
        g.visibility.controller.value = 0.75        		
		g.showVertexColors = true
        g.vertexColorType = #alpha		  
      )--endif
    )--nextg
  )--btntransp  
  
  
  
  

  /*
  on btnZone pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "zone"
        setuserprop g "type" "vis"
        g.backfacecull = true
        g.renderable = false  
          g.boxMode = true
        g.name = uniquename "vis"
        g.wirecolor = color 0 255 0
      )--endif
    )--nextg
  )--btnzone  
    */
  
  /*
  on btnTrigZone pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "zone"
        setuserprop g "type" "trig"
        g.backfacecull = true
        g.renderable = false  
          g.boxMode = true
        g.name = uniquename "trig"
        g.wirecolor = color 255 0 128
      )--endif
    )--nextg
  )--btntrigzone 
*/  
  /*
  on btnSolid pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "none"
        setuserprop g "type" "none"
        g.backfacecull = true
        g.renderable = true  
          g.boxMode = false
        g.name = uniquename "solid"
        g.wirecolor = color 128 32 256

      )--endif
    )--nextg
  )--btnvator
  */
  fn setMapScale s =
  (
    c = meditMaterials[1]
    c.showInViewport = true

    b = MapScalerOSM()
    b.name = "scalemap"
    b.scale = s  --128x128 skin 
    -- addModifier <node> <modifier> [before:index] 
  --  addModifier a b
    
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        if (g.material == undefined ) then ( g.material = c )
        if (g.modifiers["scalemap"] == undefined) then
        ( addModifier g b )    
      )--endif
    )--nextg
    
  )--mapscale

  on btnMapScale pressed do
  ( setMapScale 256 )
  /*
  fn makeGeneric =
  (
    local vecIndex = #([1,2,3],[1,3,4],[1,4,5],[2,6,7],[2,7,3],[3,7,8],[3,8,4],[4,8,9],[4,9,5],[6,11,12],
      [6,12,7],[7,12,13],[7,13,8],[8,13,14],[8,14,9],[11,16,17],[11,17,12],[12,17,18],[12,18,13],
      [13,18,19],[13,19,14],[16,20,17],[17,20,18],[18,20,19],[5,10,1],[1,10,2],[9,10,5],[2,10,6],
      [9,14,15],[9,15,10],[10,15,11],[10,11,6],[19,15,14],[11,15,16],[20,15,19],[16,15,20]) 
    local vecVert = #([-0.000598867,0,31.4738],[0.0387433,0,31.4738],[0.0190722,0.0340713,31.4738],
      [-0.02027,0.0340713,31.4738],[-0.039941,0,31.4738],[31.4732,0,15.7369],[15.7363,27.2571,15.7369]
      ,[-15.7375,27.2571,15.7369],[-31.4743,-2.75152e-006,15.7369],[-0.000598867,0,15.7369],
      [31.4732,0,-15.7369],[15.7363,27.2571,-15.7369],[-15.7375,27.2571,-15.7369],
      [-31.4743,-2.75152e-006,-15.7369],[-0.000598867,0,-15.7369],[0.0387433,0,-31.4738],
      [0.0190722,0.0340713,-31.4738],[-0.02027,0.0340713,-31.4738],[-0.039941,0,-31.4738],
      [-0.000598867,0,-31.4738]) 
    local m

    m = mesh vertices:vecVert faces:vecIndex 
    m.renderable = false
    m.backfacecull = true
    m.name = uniquename "actor"
    setuserprop m "spec" "actor"
    setuserprop m "type" "unknown"
    select m
    m
  )--makegeneric

  on btnGeneric pressed do
  ( makeGeneric() )
*/
/*
  -- todo -- wire color 
  on btnRedKey pressed do 
  (    m = makeGeneric();  setuserprop m "type" "redkey";  m.name = uniquename "redkey" ; m.wirecolor = color 255 0 0 )
  on btnBlueKey pressed do 
  (    m = makeGeneric() ; setuserprop m "type" "bluekey"; m.name = uniquename "bluekey"; m.wirecolor = color 0 0 255  )
  on btnGreenKey pressed do 
  (    m = makeGeneric() ; setuserprop m "type" "greenkey"; m.name = uniquename "greenkey" ; m.wirecolor = color 0 255 0  )
  */
  

  
  /*
  on btnMonster pressed do
  ( makeMonster() )
  
  on btnStart pressed do
	(
	  m = makeMonster()
		m.name = uniquename "start"
		setuserprop m "spec" "start"
		setuserprop m "type" "start"
	)--btnstart
	
	on btnExit pressed do
	(
	  m = makeMonster()
		m.name = uniquename "exit"
		setuserprop m "spec" "exit"
		setuserprop m "type" "exit"
	)--btnstart
  */
  
  
  
)--misc



if (currBool == undefined) then
( global currBool = undefined )

Rollout quickBoolRoll "Quick boolean"
(  
	button btnPick "pick a" across:5
	button btnSela "sel a"
	button btnAdd "add b"
	button btnSub "sub b"
     button btnMerge "merge b"
    
	button btnDecFlip "decal b (auto flip)" across:3
	button btnDec "decal b" 
    button btnInter "inter b"
    
	button btnFlip "flip" across:3
	button btnDual "dualside"
	--button btnTopoly "topoly"
	button btnTomesh "tomesh"

	on quickBoolRoll open do 
	(
		--checking if deleted is tricky
		--so just reset on load
		currBool = undefined
	)--onopen
	
	on btnSela pressed do 
    (
        if (currBool != undefined) then
        ( select currBool ) 
    )--btnsela


	
					
    
	on btnPick pressed do 
    (
       a = selection[1]
		try (
			if (currBool != undefined) then
			(
			  if (a == currBool) then ( return 0 )
			  converttopoly currBool            
			)
	    )  
		catch 
		(
			format "*** % ***\n" (getCurrentException())
			currBool = undefined
		)
		
        if (a!=undefined) then
        (
            currBool = a
            a.allEdges = true
            proboolean.setoperanda a
            select a
            proboolean.SetPlanarEdgeRemoval a 2
        )--endif
    )--btnpick

	on btnAdd pressed do 
    (
       try ( 
          if (currBool!=undefined) then
          (
            c = selection[1]
			  turnToBrush c	
			a = snapshot c
		    b = currBool		
		    proboolean.SetBoolOp  b	0
		    proboolean.setoperandb b a 2 1			
          )--endif
		)
		 catch (format "*** % ***\n" (getCurrentException()))

    )--btnadd

	on btnSub pressed do 
    (
        try ( 
            if (currBool!=undefined) then
            (
			  c = selection[1]
				turnToBrush c	
			  a = snapshot c
			  b = currBool		
              proboolean.SetBoolOp  b	2
              proboolean.setoperandb b a 2 1		
            )--endif                
        )
		 catch (format "*** % ***\n" (getCurrentException()))

    )--btnsub

    on btnMerge pressed do 
    (
        try ( 
            if (currBool!=undefined) then
            (
			  c = selection[1]
			  turnToBrush c	
			  a = snapshot c
              b = currBool		
              proboolean.SetBoolOp  b 4
              proboolean.setoperandb b a 4 1		
            )--endif                
        )
		 catch (format "*** % ***\n" (getCurrentException()))

    )--btnmerge


    
    on btnInter pressed do 
    (
        try ( 
            if (currBool!=undefined) then
            (
			  a = selection[1]
			  b = currBool		
              proboolean.SetBoolOp  b 1
              proboolean.setoperandb b a 1 1		
            )--endif                
        )
		 catch (format "*** % ***\n" (getCurrentException()))

    )--btninter

	on btnTomesh pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        ( 
            converttomesh a
            if (currBool == a) then ( currBool = undefined )
        )
    )--btnpoly

    
	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        ( 
            converttopoly a
            if (currBool == a) then ( currBool = undefined )
        )
    )--btnpoly

  fn qbFlipMesh a = 
	(
		if (a!=undefined) then
        (
         b = a.modifiers["normal"]
         if (b == undefined) then
         (   b = Normalmodifier();    addModifier a b )
          b.flip = not (b.flip) 
        )--endif
	)--flipmesh

	on btnFlip pressed do 
    (
        a= selection[1]
		qbFlipMesh a
    )--btnflip
    
    
			
		fn qbDualSide a =
		(
			if (a!=undefined) then
			(
			 converttopoly a
			 d = snapshot a
			 converttopoly d
			 b = a.modifiers["normal"]
			 if (b == undefined) then
			 (   b = Normalmodifier();    addModifier a b )
			  b.flip = not (b.flip) 
			 converttopoly a
			  a.attach d d	
			 converttopoly a
			)--endif
			
		)--qbdual
		
	on btnDual pressed do 
    (
        a= selection[1]
		qbDualSide a
    )--btnflip
    
	

    
	--need to select mesh to decalise (subbed)
	-- and add decel subbed (with cookie)
	fn qbDecMesh = 
	(
		  try ( 
			  if (currBool!=undefined) then
			  (
				w = selection[1]
				  
				converttopoly currBool      
				a = snapshot currBool
				  currBool = a
					proboolean.setoperanda a
					select a
					proboolean.SetPlanarEdgeRemoval a 2

				--add
					a = w
					b = currBool		
					proboolean.SetBoolOp  b	0
					proboolean.SetCookieCut b true
					proboolean.setoperandb b a 2 1		
				select b	
				
			    g = b
				setuserprop g "spec" "semi_blend"
				setuserprop g "type" "semi"
				   g.backfacecull = true
					g.renderable = true  
					g.name = uniquename "blend"
					g.wirecolor = color 168 99 200
					g.visibility = bezier_float() 
					g.visibility.controller.value = 1.00   
					g.showVertexColors = true
					g.vertexColorType = #alpha 		
			  )--endif
		)
		 catch (format "*** % ***\n" (getCurrentException()))

	)--btndec
	
	on btnDec pressed do 
	(
	   qbDecMesh()
	)--btndec
		
	on btnDecFlip pressed do 
	(
	   a= selection[1]
	   qbFlipMesh a
	   qbDecMesh()
	)--btndec
	
)--rolloutName





rollout skinRoll "Surface Skin Blend Page"
(
    
    group "surface"
    (
   --   button btnMapScale "Mapscale sel 256" across:5
    --  button btnTransp "SetTransp"
      button btnSemi "SetSemi" across:4
      button btnBlend "SetBlend"
      button btnNovis "SetNoVis"
      button btnNobul "SetNoBul"
        
      button btnTwoSide "SetTwoSide" across:3
      button btnAlphTest "SetAlphaTest"
		
	  button btnLightBlock "Lightmap blocker"
    )
    
    group "semitransp"
    (
	    button btnAlpha100 "alpha 1.00" across:4
        button btnAlpha75 "alpha 0.75"
        button btnAlpha50 "alpha 0.50"
        button btnAlpha25 "alpha 0.25"      
    )
    
	
	on btnAlpha100 pressed do
    (
        vec = selection
        for g in vec do
        (      if (iskindof g geometryclass) then ( setVertAlpha g 255  ) )        
    )--alpha75
	
    on btnAlpha75 pressed do
    (
        vec = selection
        for g in vec do
        (      if (iskindof g geometryclass) then ( setVertAlpha g  192  ) )        
    )--alpha75
    
    on btnAlpha50 pressed do
    (
        vec = selection
        for g in vec do
        (      if (iskindof g geometryclass) then ( setVertAlpha g  128  ) )        
    )--alpha50
    
    on btnAlpha25 pressed do
    (
        vec = selection
        for g in vec do
        (      if (iskindof g geometryclass) then ( setVertAlpha g 64  ) )        
    )--alpha25
    
	/*
    	on btnLightBlock pressed do 
    (
        a= selection[1]
		if (a==undefined) then ()
		else
		(
		 qbDualSide a
		 set
		)
    )--btnflip
	*/
  on btnLightBlock pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "block" "1"
        setuserprop g "noexport" "1"
        g.backfacecull = true
        g.renderable = false  
        g.name = uniquename "lightblock"
        g.wirecolor = color 33 33 33
        g.visibility = bezier_float() 
        g.visibility.controller.value = 0.75       
      )--endif
    )--nextg
  )--btnlightblock 

  on btnSemi pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setVertAlpha g 128
        setuserprop g "spec" "semi"
        setuserprop g "type" "semi"
         g.backfacecull = true
         g.renderable = true  
         g.name = uniquename "semi"
         g.wirecolor = color 168 99 64
         g.visibility = bezier_float() 
         g.visibility.controller.value = 0.75       
		 g.showVertexColors = true
         g.vertexColorType = #alpha 		  
      )--endif
    )--nextg
  )--btnsemi 
    
  on btnBlend pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "semi_blend"
        setuserprop g "type" "semi"
        g.backfacecull = true
        g.renderable = true  
        g.name = uniquename "blend"
        g.wirecolor = color 168 99 200
        g.visibility = bezier_float() 
        g.visibility.controller.value = 1.00   
		g.showVertexColors = true
        g.vertexColorType = #alpha 		  		  
      )--endif
    )--nextg
  )--btnblend

  
  on btnNovis pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "novis"
        setuserprop g "type" "novis"
        g.backfacecull = true
        g.renderable = true  
        g.name = uniquename "novis"
        g.wirecolor = color 168 77 66
        g.visibility = bezier_float() 
        g.visibility.controller.value = 0.50   
		g.showVertexColors = true
        g.vertexColorType = #alpha 		  		  
      )--endif
    )--nextg
  )--btnnovis
  
  on btnNobul pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "nobul_novis"
        setuserprop g "type" "nobul"
        g.backfacecull = true
        g.renderable = true  
        g.name = uniquename "nobul"
        g.wirecolor = color 99 77 155
        g.visibility = bezier_float() 
        g.visibility.controller.value = 0.50   
		g.showVertexColors = true
        g.vertexColorType = #alpha 		  		  
      )--endif
    )--nextg
  )--btnnobul
  
  
    on btnTwoSide pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "semi_twoside"
        setuserprop g "type" "semi"
        g.wirecolor = color 64 240 64
        g.backfacecull = false
        g.renderable = true  
        g.name = uniquename "TwoSide"
      )--endif
    )--nextg
  )--btntwoside
  
 on btnAlphTest pressed do
  ( 
    vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (
        setuserprop g "spec" "semi_twoside_blend_alpha"
        setuserprop g "type" "semi"
        g.backfacecull = false
        g.renderable = true  
        g.name = uniquename "TwoSide"
        g.wirecolor = color 230 64 64
		g.showVertexColors = true
        g.vertexColorType = #alpha 		  		  
      )--endif
    )--nextg
  )--btnalphtest
  
    


group "spec"
  (
	button btnAnimScrollx "scrollx" across:8
	button btnAnimScrolly "scrolly"
	button btnAnimSwim "swim"
	button btnAnimRot "rot"
	button btnAnimInv "inv"
	button btnAnimFast "fast"
	button btnAnimAdd "add"
	button btnAnimUnlit "unlit"

      --collision spec
   button btnAnimRail "rail" across:6
   button btnAnimIce "ice"
   button btnAnimSticky "sticky"
   button btnAnimMud "mud"
   button btnAnimLava "lava"
   button btnAnimNodecal "nodecal"
  )  
  
 on btnAnimScrollx pressed do  (  addSpecToSel "scrollx" )
 on btnAnimScrolly pressed do  (  addSpecToSel "scrolly" )
 on btnAnimSwim pressed do  (  addSpecToSel "swim" )
 on btnAnimRot pressed do  (  addSpecToSel "rot" )
 on btnAnimInv pressed do  (  addSpecToSel "inv" )
 on btnAnimFast pressed do  (  addSpecToSel "fast" )
 on btnAnimAdd pressed do  (  addSpecToSel "add" )
 on btnAnimUnlit pressed do  (  addSpecToSel "unlit" )

  on btnAnimRail pressed do  (  addSpecToSel "rail" )
  on btnAnimIce pressed do  (  addSpecToSel "sticky" )
  on btnAnimIce pressed do  (  addSpecToSel "ice" )
  on btnAnimMud pressed do  (  addSpecToSel "mud" )
  on btnAnimLava pressed do  (  addSpecToSel "lava" )
  on btnAnimNodecal pressed do  (  addSpecToSel "nodecal" )
    
    
    
    
  group "mapscale"
  (
     button btnMapScale128 "Mapscale 128"     across:4
	 button btnMapScale "Mapscale 256"
	 button btnMapScale512 "Mapscale 512"
	 button btnMapScale1024 "Mapscale 1024"
  )
   	
	fn setMapScale sc =
	(
		c = meditMaterials[1]
		c.showInViewport = true

		b = MapScalerOSM()
		b.name = "scalemap"
		b.scale = sc --128  --128x128 skin 
		-- addModifier <node> <modifier> [before:index] 
	--	addModifier a b
		
		vec = selection
		for g in vec do
		(
			if (iskindof g geometryclass) then
			(
				if (g.material == undefined ) then ( g.material = c )
				if (g.modifiers["scalemap"] == undefined) then
				( addModifier g b ) 
                else ( g.modifiers["scalemap"].scale = sc ) 
			)--endif
		)--nextg	
	)--mapscale
	
    on btnMapScale128 pressed do	( setMapScale 128 )
	on btnMapScale pressed do	( setMapScale 256 )
	on btnMapScale512 pressed do	( setMapScale 512 )
  	on btnMapScale1024 pressed do	( setMapScale 1024 )
  
    group "matpage"
    (    
      --  button btnRescanPage "rescan" 
        --button btnSpecPage "specpage" 
        button btnPage0 "page0" across:5
        button btnPage1 "page1"
        button btnPage2 "page2"
        button btnPage3 "page3"
        button btnPage4 "page4"
        button btnPage5 "page5"  across:5
        button btnPage6 "page6"
        button btnPage7 "page7"
        button btnPage8 "page8"
        button btnPage9 "page9"
    )   
    
    --need a rescan button? or rescan on every page change?

  --  local dir = getFiles (skinDir+"*.png")

   -- on btnRescanPage pressed do    (  dir = getFiles (skinDir+"*.png") )

	fn setMatSlot slot fname = 
	(
	   --m = sceneMaterials["slot_"+(slot as string)] 
	  local m, str
		str = getFilenameFile fname	
	   m = sceneMaterials[str]
	   if (m == undefined) then 
		(  m = Standard()
			m.name = str
			m.diffusemap = Bitmaptexture()
			m.diffusemap.filename = fname
			m.showInViewport = true
		)--endif 
    --changes this to contain 
		if (m.name == "sky") then ( m.self_illumination = 100 )
		if (m.name == "lava") then ( m.self_illumination = 100 )
	   meditMaterials[slot] = m   
	)--setmatslot

  /*
    fn setSpecPage = 
    (
        setMatSlot 1 skinDir+"fullblack.png"
        setMatSlot 2 skinDir+"fullwhite.png"
        setMatSlot 3 skinDir+"lava.png"
        setMatSlot 4 skinDir+"sky.png"        
    )--setspecpage
         
    on btnSpecPage pressed do    ( setSpecPage() )
    */
    
    fn setMatPage page = 
    (
      local dir
      local sdir
      local num 
      local nmat
      
      sdir = (skinDir+"page"+ (page as string) +"\\*.png")
      dir = getFiles sdir 
 
        nmat = 16
        nmat = 16+6
      
      num = dir.count
      if (num > nmat) then ( num = nmat )
      
      for i = 1 to num do
      ( setMatSlot i  dir[i] )

	  if (MatEditor.isOpen() == false) then   ( MatEditor.Open() )
    )--setmatpage 
    
    /*
    fn setMatPage page =
    (
        for p in dir do
        (
         format "% \n" (getFilenameFile  p)    
        )--nextp
        
        local nmat
        nmat = 16
        nmat = 16+6
        
        num = dir.count
        k = 1
        start = 1 + (page * (nmat+1))
        if (start > num-(nmat)) then (start = num-(nmat))
        if (start < 1) then ( start = 1)
        
            for i = 0 to (nmat) do
            (
                k = i + start
                if (k > num) then ( continue )
                format "i % k %[%]  - % \n" i k num dir[k]
                --setMatSlot (7+i)  dir[k]
                setMatSlot (1+i)  dir[k]
            )--nexti

        if (MatEditor.isOpen() == false) then   ( MatEditor.Open() )
    )--setmatpage
    */
    
    on btnPage0 pressed do    ( setMatPage 0 )
    on btnPage1 pressed do    ( setMatPage 1 )
    on btnPage2 pressed do    ( setMatPage 2 )
    on btnPage3 pressed do    ( setMatPage 3 )
    on btnPage4 pressed do    ( setMatPage 4 )
    on btnPage5 pressed do    ( setMatPage 5 )
    on btnPage6 pressed do    ( setMatPage 6 )
    on btnPage7 pressed do    ( setMatPage 7 )
    on btnPage8 pressed do    ( setMatPage 8 )
    on btnPage9 pressed do    ( setMatPage 9 )
    
    
    
    
    
    
    
    
      group "vertcolor"
    (
        button btnVertColor "Show vert color (sel)" across: 3 
        button btnVertAlpha "Show vert alpha (sel)"  
        button btnNoVertColor "Dont show (sel)"  
    )
    
      on btnNoVertColor pressed do 
  (  
   vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (  
		g.showVertexColors = false
      )--endif
    )--nextg
  )--btnvertcolor
  
  on btnVertColor pressed do 
  (  
   vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (  
		g.showVertexColors = true
        g.vertexColorType = #color 		  
      )--endif
    )--nextg
  )--btnvertcolor

  on btnVertAlpha pressed do 
  (
	vec = selection
    for g in vec do
    (
      if (iskindof g geometryclass) then
      (  
		g.showVertexColors = true
        g.vertexColorType = #alpha  
      )--endif
    )--nextg
  )--btnvertcolor

    
    
    
)--pagetest







fn getRndTag = 
(
    d = getlocaltime()
    str = (random 1 999) as string
    str = "tag" + str + (d[8] as string)
)--getrndtag

Rollout quickTagRoll "Quick Tag"
(  
    
   edittext tagname bold:true text:(getRndTag()) across:5

    button btnRndTag "rndtag"
    button btnAssign  "assign"
    button btnCopyTag  "copy tag"
    button btnCopyName  "copy name"
  
   on btnCopyTag pressed do
    (
       g = selection[1]
		if (g!= undefined) then
		(
			t = getuserprop g "wtag"
			if (t != undefined) then
			( tagname.text = t )
		)--endif
    )--btnrndtag
	
	
	on btnCopyName pressed do
    (
       g = selection[1]
		if (g!= undefined) then
		(
			tagname.text = copy g.name
		)--endif
    )--btnrndtag
	
    on btnRndTag pressed do
    (
        tagname.text = getRndTag()
    )--btnrndtag
    
    on btnAssign pressed do
    (
        for g in selection do
        (
           if (iskindof g geometryclass) then  
            (
                if (g.renderable == false) then
                (
                    setuserprop g "wtag" tagname.text
                )--endif5
           )--endif3            
        )--nextg
		if (selection.count == 1) then
		( select selection[1] )
    )--btnassign
    
    
)--tagroll

Rollout quickWalkRoll "Walkthru"
(  
	button btnWalkThru "Walk thru 4096" across:3
	button btnWalkThruSlow "Walk thru 2048 "
	button btnWalkThruVerySlow "Walk 1024"
	button btnWalk512 "Walk 512" across:3
	button btnWalk256 "Walk 256"
	button btnWalk128 "Walk 128"
	button btnHideVisZone "Hide viszones" across:2
	button btnUnHideVisZone "UnHide viszones"
    
    button btnClampOn "Clamp on" across:2
    button btnClampOff "Clamp off"
    
   on btnClampOn pressed do  ( setClampOn() )
    on btnClampOff pressed do    ( setClampOff() )

	

	
	on btnHideVisZone pressed do
	(
		for g in geometry do
		(if (getuserprop g "spec" == "zone") then
			( if (getuserprop g "type" == "vis") then
			 (	 hide g	 )	) )
	)--hideviszone
	
   on btnUnHideVisZone pressed do
	(
		for g in geometry do
		(if (getuserprop g "spec" == "zone") then
			( if (getuserprop g "type" == "vis") then
			 (	 unhide g	 )	) )
	)--unhideviszone
	
	fn resetWalkThru =
	(
		walkThroughOps.lockVertical = false
		walkThroughOps.lockHorizontal  = false
	    walkThroughOps.stepSize = 4096
		walkThroughOps.accelerate = false		
	)--resetwalk
	
	--press up arrow to enable
	--change in customize to use wasd
	on btnWalkThru pressed do
	(		resetWalkThru();	 walkThroughOps.stepSize = 4096	)
	
	on btnWalkThruSlow pressed do
	(			resetWalkThru();		 walkThroughOps.stepSize = 2048	)
	
	on btnWalkThruVerySlow pressed do
	(			resetWalkThru();		 walkThroughOps.stepSize = 1024	)

	on btnWalk512 pressed do
	(		resetWalkThru();	 walkThroughOps.stepSize = 512	)
	
	on btnWalk256 pressed do
	(		resetWalkThru();	 walkThroughOps.stepSize = 256	)

	on btnWalk128 pressed do
	(		resetWalkThru();	 walkThroughOps.stepSize = 128	)

	
)--walkthru

Rollout quickRoomRoll "Quick Room"
(  

	group "scale"
	(
		button btnBase128 "Base128" across:4
		button btnBase256 "Base256"
		button btnBase512 "Base512"
		button btnBase1024 "Base1024"
	)	
	
	--512 is 1.0
	on btnBase128 pressed do ( wbase = 0.25 )
	on btnBase256 pressed do ( wbase = 0.5 )
	on btnBase512 pressed do ( wbase = 1)
	on btnBase1024 pressed do ( wbase = 2 )
	
	group "custom"
	(
	 spinner spinAW "AW" range:[1, 32, 3] scale:1 across:3
	 spinner spinAH "AH" range:[1, 32, 3] scale:1  	
	 spinner spinAD "AD" range:[1, 32, 3] scale:1  	
		button btnCustRoom "Custom Room" across:3
		button btnCustBox "Custom Box"
		checkbutton btnBoxFrontView "Front of view" checked:(placeFrontView==1)
	)
	

	on btnBoxFrontView changed state do
	(
	  if state == on then   (	placeFrontView = 1 )
	  else ( placeFrontView = 0 )
	)--frontview
		
	on btnCustRoom pressed do
	( 
		aw = spinAW.value 
		ah = spinAH.value 
		ad = spinAD.value 
		a = makeEmptBox (aw*512)  (ad*512) (ah*512)   aw ad ah    
		select a 
	)--custroom
	
	on btnCustBox pressed do
	( 
		aw = spinAW.value 
		ah = spinAH.value 
		ad = spinAD.value 
		a = makeSolidBox (aw*512)  (ad*512) (ah*512)   aw ad ah    
		select a 
	)--custbox
	
	
	group "classic"
	(
		button btnQuickBox "Quickroom"  across:3
		button btnQuickBoxTall "QuickroomTall" 
		button btnTopoly "topoly"
		button btnQuickBoxBig "QuickroomBig" across:3 
		button btnQuickBoxLong "QuickroomLong" 
		button btnQuickBoxLong3 "QuickroomLong3" 
		button btnQuickBoxNotBig "QuickroomNotasBig" across:3
		button btnQuickBoxSmall "QuickroomSmall" 
		button btnQuickBoxShort "QuickroomShort" 
		button btnQuickMini "Minibox"  across:3
		button btnQuickBox3 "Quickroom3" 
		button btnQuickBoxShort3 "QuickroomShort3" 
	)

	
	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        ( 
            converttopoly a
            if (currBool == a) then ( currBool = undefined )
        )
    )--btnpoly
	
	on btnQuickPlane pressed do
	( a = makePlane 256 256 2 2 ; select a )
		
	on btnQuickPlaneMid pressed do
	( a = makePlane 512 512 2 2 ; select a )
	
	on btnQuickPlaneLarge pressed do
	( a = makePlane 1024 1024 4 4 ; select a )
	
	
	on  btnQuickMini  pressed do
	 (      a = makeSolidBox 512 512 512 2 2 2  ; select a          )
	
    -- next create at currently selected object .. ?
    on btnQuickBox3 pressed do
    (      a = makeEmptBox 1536 1536 1024 3 3 2  ; select a          )

	on  btnQuickBoxShort3  pressed do
	 (      a = makeEmptBox 1536 1536 512 3 3 1  ; select a          )	


	on  btnQuickBoxShort  pressed do
	 (      a = makeEmptBox 1024 1024 512 2 2 1  ; select a          )	
		
    -- next create at currently selected object .. ?
    on btnQuickBox pressed do
    (      a = makeEmptBox 2048 2048 1024 4 4 2  ; select a          )
    
    on btnQuickBoxTall pressed do
    (     a =   makeEmptBox 2048 2048 2048  4 4 4 ; select a           )


	
	on btnQuickBoxSmall pressed do
    (      a = makeEmptBox 1024 1024 1024 2 2 2  ; select a          )
	
	
		
    on btnQuickBoxNotBig pressed do
    (      a = makeEmptBox 4096 4096 1024 8 8 2  ; select a          )
	
    on btnQuickBoxBig pressed do
    (      a = makeEmptBox 4096 4096 2048 8 8 4  ; select a          )

    on btnQuickBoxLong pressed do
    (      a = makeEmptBox 4096 2048 1024 8 4 2  ; select a          )

    on btnQuickBoxLong3 pressed do
    (      a = makeEmptBox 2048 4096 1024 4 8 2  ; select a          )
    
	
)--quickroom


Rollout quickPrefabRoll "Quick Prefab"
(  
	button btnEmpt "Instant emptyroom" across:2
	button btnInvZoneExamp "Invade example"

	button btnCamp "Fps camera" across:3
	button btnWalkThru "Walk thru 4096" 
	button btnTopoly "topoly"



    button btnClampOn "Clamp on" across:3
	button btnWalk1024 "Walk thru 1024" 
    button btnClampOff "Clamp off"

	button btnGridFix16 "gridfix16" across:5
	button btnGridFix32 "gridfix32" 
	button btnGridFix64 "gridfix64" 
	button btnGridFix128 "gridfix128" 
	button btnNoGridFix "nogridfix"
	
    button btnSetFov90 "set fov90" across:2
    button btnPrintInfo "debinfo"
	
    
    on btnPrintInfo pressed do
    (
        clearListener()
        format "walkThroughOps.stepSize % \n"    walkThroughOps.stepSize 
        format "viewport.getFOV % \n"  (viewport.getFOV())
    )--printinfo
    

    on btnSetFov90 pressed do
    (
       if (viewport.numViews == 4) then
        (     viewPort.activeViewport = 4  )
        else ( viewPort.activeViewport = 1  )
         --viewport.SetFOV 60  -- i guess they dont use vertical .. 
         viewport.SetFOV 90
         completeRedraw()

    )--setfov90
	
	 on btnGridFix16 pressed do 	   ( autoGridSize = 16.0;  autoGridFix() )
	 on btnGridFix32 pressed do 	   ( autoGridSize = 32.0;  autoGridFix() )
	 on btnGridFix64 pressed do 	   ( autoGridSize = 64.0;  autoGridFix() )
	 on btnGridFix128 pressed do 	   ( autoGridSize = 128.0;  autoGridFix() )
     on btnNoGridFix pressed do (  remGridFix() )

	  
    on btnClampOn pressed do  ( setClampOn() )
    on btnClampOff pressed do    ( setClampOff() )

	
	/*
	button btnQuickPlane "quick Plane" across:3
	button btnQuickPlaneMid "quick Plane Mid"
	button btnQuickPlaneLarge "quick Plane Large"
	*/
	

	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        ( 
            converttopoly a
            if (currBool == a) then ( currBool = undefined )
        )
    )--btnpoly
	
	on btnCamp pressed do
	(
		c = freecamera()
		c.fov = 75.178 --60 vertical -- but cannot set vertical because whatevs
		c.fovType  = 2
		rotate c (eulerangles 90 0 0)

	)--btncamp
    
    
    
	
    fn resetWalkThru =
	(
        viewport.activeViewport = 4
        
		walkThroughOps.lockVertical = false
		walkThroughOps.lockHorizontal  = false
	    walkThroughOps.stepSize = 4096
		walkThroughOps.accelerate = false		
	)--resetwalk
	
	on btnWalkThru pressed do
	(
        resetWalkThru();	 
        walkThroughOps.stepSize = 4096.0
        print "btnwalk4096"
    )--walk4096

    on btnWalk1024 pressed do
	(	
        resetWalkThru();	
        walkThroughOps.stepSize = 1024.0	
        print "btnwalk1024"
    )--walk1024

    --doesnt work well 
--    on quickPrefabRoll open do 
 --  ( resetWalkThru();	 walkThroughOps.stepSize = 4096 )
	
    on btnEmpt pressed do
    (
        if (viewport.numViews == 4) then
        (
        viewPort.activeViewport = 4
        --viewport.SetFOV 60  -- i guess they dont use vertical .. 
        viewport.SetFOV 90
        completeRedraw()
        )--endif

		setgridspacing 16
		setgridmajorlines 8
        makeEmptBox 2048 2048 1024 4 4 2
        make_start()

		autoGridFix()

        --ignores this bit for some reason
        --on the first call 
      		resetWalkThru();	 walkThroughOps.stepSize = 4096	
		

    )--btnempt
    
    on btnInvZoneExamp pressed do
    (
        a = box()
        a.width = a.length = a.height = 512
        move a [-768,512,0]
        select a
        set_invzone()
        
        ia = a
        
        a = box()
        a.width = a.length = a.height = 512
        move a [768,512,0]
        select a
        set_targzone()
        
        ta = a
        
        setuserprop ia "extra"  (copy ta.name)
        
        a = box()
        a.width = a.length = a.height = 256
        move a [-768+256,512,512+64]
        select a
        set_trigzone()
        
        za = a
        
        setuserprop za "wtag" "examptag1"
        setuserprop ia "wtag" "examptag1"
        
        a = makeMonster()
        move a  ia.pos
        
        ma = a

        a = makeMonster()
            a.name = uniquename "marker"
	  	   setuserprop a"spec" "marker"
		   setuserprop a"type" "marker"
        move a ta.pos
        
        mb = a


        select #(ia,ta,za,ma,mb)
        
        
        
    )--btninvzone

)--prefabroll


try  (   closeRolloutFloater raw4mToolx )  catch ( )
global raw4mToolx = newRolloutFloater "RAW Map Tool XX" 350 640 50 50
addRollout rawMapRoll raw4mToolx
addRollout quickPrefabRoll raw4mToolx
addRollout quickRoomRoll raw4mToolx
quickRoomRoll.open = false
addRollout quickWalkRoll raw4mToolx
quickWalkRoll.open = false
addRollout xlightRollx raw4mToolx
xlightRollx.open = false
addRollout quickBoolRoll raw4mToolx
quickBoolRoll.open = false
addRollout skinRoll raw4mToolx
skinRoll.open = false
addRollout quickTagRoll raw4mToolx
quickTagRoll.open = false
addRollout miscToolRollx raw4mToolx
miscToolRollx.open = false
addRollout propToolRollx raw4mToolx
