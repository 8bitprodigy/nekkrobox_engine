
-- http://docs.autodesk.com/3DSMAX/15/ENU/MAXScript-Help/index.html?url=files/GUID-BFE0D012-E8F6-4903-B3C5-ABDA06F4F18C.htm,topicNumber=d30e103771
-- it simple, only thing is that vertex index starts at 1

/*
mesh vertices:<array_of_point3s> \
faces:<array_of_point3s> \
[ materialIDs:<array_of_integers> ] \
[ tverts:<array_of_point3s> ]
*/


-- i wonder if this has the same bugs as the old one with the box 
		-- seems so .. but im not sure why
-- todo -- copymesh tool (?)
-- store frequently used meshes (for some reasons)

 fn meshToVec mscale mdl out = 
 (
    local vecVert, vecUv, vecIndex
    
    vecVert = #()
    vecUv = #()
    vecIndex = #()
      
    m = snapshot mdl
    m.name = uniquename "export"
    converttomesh m

    numface = meshop.getnumfaces m
    numvert = meshop.getnumverts m
    if  ((meshop.getMapSupport m 1) == false)  then		(	meshop.defaultMapFaces m 1	)

    for i = 1 to  numface do
    (
      f = getface m i
      mf = meshop.getmapface m 1 i 
     
		 append vecIndex f
		
      for v = 1 to 3 do
      (
       -- pos = in coordsys local  getvert m f[v]
        pos = in coordsys m.transform  getvert m f[v]
        uv = meshop.getmapvert m 1 mf[v]
        
		--pos.x *= mscale;		pos.y *= mscale; 		pos.z *= mscale
		
        k = f[v]
        vecUv[k] = uv
        vecVert[k] = pos
        
      )--nextv
    )--nexti
	
	delete m 
	
	--format "-- % % % \n" vecIndex.count vecUv.count vecVert.count
    --format "vecIndex % \n" vecIndex
   -- format "vecUv % \n" vecUv
    --format "vecVert % \n" vecVert
	 
    --format "\n"
	format "vecIndex_% = #(" mdl.name to:out
	num = vecIndex.count
	for i = 1 to num do
	( format "%" vecIndex[i] to:out; if(i!=num)then(format "," to:out) )
	format ") \n" to:out
	
	format "vecVert_% = #(" mdl.name to:out
	num = vecVert.count
	for i = 1 to num do
	( format "%" vecVert[i] to:out; if(i!=num)then(format "," to:out) )
	format ") \n" to:out
		
	--format "pos_% = [%,%,%] \n" mdl.name mdl.pos.x mdl.pos.y mdl.pos.z to:out
	format "\n" to:out
	
	
	-- m = mesh vertices:vecVert faces:vecIndex tverts:vecUv
	-- select m
  )--meshtovec

  
  fn meshToExport mscale mdl out =
  (
     format "\n" to:out
     format "scaleVec vecVert_% sf"  mdl.name to:out
	  
	 format "\n" to:out
	 format " m = mesh  vertices:vecVert_%  faces:vecIndex_% \n" mdl.name mdl.name to:out
	 format " m.name=\"%\" \n" mdl.name to:out
	 format " m.renderable = false \n" to:out
	 format " m.backfacecull = true \n" to:out	
	 format " m.rotation.controller = tcb_rotation()	\n" to:out
	  if (mdl.boneenable) then ( format " m.boneenable = true \n" to:out )
	  
	  pos = in coordsys world mdl.pos
	  --if (mdl.parent !=undefined) then
	  --( pos = in coordsys mdl.parent mdl.pos )
      --pos.x *= mscale; pos.y *= mscale; pos.z *= mscale
	  
	  rot = mdl.rotation
	  --if (mdl.parent !=undefined) then
	  --( rot = in coordsys mdl.parent mdl.rotation )
	  
	 -- mat = mdl.transform

	 format " m.rotation = quat % % % % \n" rot.x rot.y rot.z rot.w to:out
	 --format " m.pos = [%,%,%] \n" pos.x pos.y pos.z to:out
	 format " m.pos = [%*sf,%*sf,%*sf] \n" pos.x pos.y pos.z to:out
	  
 	 -- need to reset matrices  anyway -- it just doesnt seem to work  
	 --format " m.transform = matrix3 % % % % \n" mat.row1 mat.row2 mat.row3 mat.row4 to:out
	 format " m.wirecolor = color % % % \n" mdl.wirecolor.red  mdl.wirecolor.green mdl.wirecolor.blue to:out
	 -- already sorted in geometry by link order
	 format " mesh_% = m \n" mdl.name to:out
	  if (mdl.parent != undefined) then
	  ( format " m.parent = mesh_% \n" mdl.parent.name to:out  )
  )--meshtoexport
  
  -- todo 
  -- save position
  -- scale
  /*
  wscale = 1.0
  wscale = 180.0 / 370.0
  --use 192 instead
--  wscale = 0.43  --wait this was 160
--  wscale = 0.59
  -- wscale = 0.51
   wscale = 0.49 
  */
  
  outfile = openfile "d:\\max2\\makeskelx7.ms" mode:"wt"

  format "sf = 1.0 \n\n" to:outfile

  format "fn scaleVec vec s  =  (	num = vec.count;	for i = 1 to num do	( vec[i] *= s ) ) \n\n"  to: outfile
  
  
  for g in geometry do
  (  
	meshToVec wscale g outfile
  )
  for g in geometry do
  (
	meshToExport wscale g outfile  
  )
 flush outfile
 close outfile
  
  
  