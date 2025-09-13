

-- saving is unoptimised by default
-- meant to be used with the anim combiner

dirName = "d:\\max2\\mesh\\"
outName = "d:\\max2\\mesh\\export.mdx4"
w_bakedchan = 0
w_optSave = 0

--w_uv1 = 1
--w_uv2 = 2

--todo -- just introduce a pivot object instead
-- and its transform will be used for the pivot
 
Rollout mdxBulkRoll "MDX4 bulk"
(

  button saveMdx "Save selected as .mdx4 (bulk) "
  button saveMdxFrameZero "Save .mdx4 frame 0 (skin frame) "
  button saveFrame "Save  .mdx4  frames (old)" --todo -- recheck if still works
  checkbutton useBaked "[Baked]" checked:false tooltip:"Use map channel 2 for export"

  button makePivot "Make Pivot "

  group "topoly"
  (
   button btnTopoly "topoly"
  )
  
	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        (   converttopoly a )
    )--topoly
    
 on makePivot pressed do
 (
	local a
	 a = getNodeByName "pivot"
	 if (a == undefined) then
	 (
	   a = PointHelperObj()
	    a.axistripod  = true
 	    a.centermarker  = true
 	    a.cross= true
	    a.box = true
        a.name = "pivot"		 
	 )
	 select a
 )--makepiv
	
	
	fn getVecMdx =
	  (
		local vecRet = #()
		local vec
		 
        if (selection.count == 1) then
        (
            g = selection[1]
            append vecRet g
        )
        else
        (
            if (selection.count > 0) then ( vec = selection )
            else (vec = geometry)
             
              for g in vec do 
              (  
                -- if (((superclassof g) == GeometryClass) and  (g.renderable) and (g.isHidden == false)) then
                 if (((superclassof g) == GeometryClass)  and (g.isHidden == false)) then
                ( append vecRet g )
              )--nextg
          )--endif
        format "count % " vecRet.count
		vecRet  
	  )--getVecMdx
	  

 
  fn getPposMdx pos uv uv2 vecVert vecUv vecUv2 =
  (
    local i, num	
    num = vecVert.count
    for i = 1 to num do
    (	if (vecVert[i] == pos) then
      (	if (vecUv[i] == uv and vecUv2[i] == uv2) then ( return i ) )
    )
  -1	--return value if not found
  )--getPposMdx  


  fn writeMeshMdx out mdl inworld = 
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
    
    vecVert = #();	vecUv = #();	vecUv2 = #();	vecNorm = #()
    vecIndex = #();	vecLook = #();	vecTemp = #()  
    vecCol = #(); 	vecAlpha= #()

    format "w_bakedchan % \n" w_bakedchan

    
    m = snapshot mdl
    m.name = uniquename "export"
    converttomesh m

    numface = meshop.getnumfaces m
    numvert = meshop.getnumverts m

    if  ((meshop.getMapSupport m 1) == false)  then		(	meshop.defaultMapFaces m 1	)
    if  ((meshop.getMapSupport m 2) == false)  then		(	meshop.defaultMapFaces m 2	)
    --vertex color is channel 0 (vertex alpha is -1 .. WHAT)
    if  ((meshop.getMapSupport m 0) == false)  then		
    (	meshop.defaultMapFaces m 0	
      i = meshop.getnumverts m; 	vec = #{1..i}
      meshop.setVertColor m 0 vec  (color 255 255 255)
    )--endif
    if  ((meshop.getMapSupport m -2) == false)  then		(	meshop.defaultMapFaces m -2	)

    --also need to build index for just vertices 
    --or just use vecindex and export more than once (?)
    
    it = 1
    found = 0
    
    trans = m.transform
	    
    if (inworld != unsupplied) then
    (
      if (inworld == true) then		( trans = matrix3 1) --world coords
      else ( format "inworld false % " m )
    )
	
	piv = getNodeByName "pivot"
	if ( piv != undefined) then
	( trans = piv.transform )
    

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
		--norm =  getNormal m f[v]
        uv = meshop.getmapvert m 1 mf[v]
        uv2 = meshop.getmapvert m 2 mf2[v]
        col = meshop.getmapvert m 0 mc[v]
        col2 = meshop.getmapvert m -2 mc2[v]
        norm = (meshop.getfacernormals m i)[v]
		
        if (w_bakedchan > 0) then ( uv = meshop.getmapvert m 2 mf2[v])
            
        found = 0		
      
      --quick check
		if (w_optSave == 1) then
		(
				ppos = findItem vecVert pos
				if (ppos != 0) then
				(
				  ppos = getPposMdx pos uv uv2 vecVert vecUv vecUv2
				  if (ppos > 0) then ( found = 1 )
				)
		)--endif
			
        if (found == 0) then
        (
          append vecVert pos;				append vecUv uv;
          append vecUv2 uv2;			append vecNorm norm
          append vecCol col;				append vecAlpha col2				
          append vecIndex it
          it += 1
        )
        else
        (	 append vecIndex ppos	)			
      )--nextv
    )--nexti
    
    delete m

    format " numface %  numVert % \n" numface vecVert.count
    
    writelong out numface
    writelong out  (vecVert.count)
    
    local mmin, mmax, mpos, rad
    
  --	mmin = in coordsys mdl.transform mdl.min
  --	mmax = in coordsys mdl.transform mdl.max
    mmin = in coordsys trans mdl.min
    mmax = in coordsys trans mdl.max
    
    rad = length( mmax-mmin)
    mpos = mmin + (mmax - mmin) * 0.5
    
    --10 float (40 bytes)
    
    writefloat out rad 		--used for frustum culling (radius of sphere that this mesh fits in)	
    writefloat out mmin.x;	writefloat out mmin.z;	writefloat out (-mmax.y)
    writefloat out mmax.x;	writefloat out mmax.z;	writefloat out (-mmin.y)
    --offset (need to add this to pivot to be on the center of the model)
    writefloat out mpos.x;	writefloat out mpos.z;	writefloat out (-mpos.y)
    

    --32 bytes reserved	
    if (inworld == true) then ( writelong out 1 ) else ( writelong out 0) --spec
    writelong out 0;	writelong out 0;	writelong out 0;
    writelong out 0;	writelong out 0;	writelong out 0;	writelong out 0
    
    --mdx4 vertex is 32 bytes   normal and color is merged
    

    for i in vecIndex do
    (		writelong out (i - 1) )--nexti

    
    num = vecVert.count
    for v = 1 to num do
    (
      pos = vecVert[v];
      uv = vecUv[v]; uv2 = vecUv2[v]
      col = vecCol[v];	col2 = vecAlpha[v]
 	 norm = vecNorm[v]
        
        --mirror vertically for opengl
        uv.y = 1.0 - uv.y
        uv2.y = 1.0 - uv2.y
      
      writefloat out pos.x;		writefloat out pos.z;		writefloat out (-pos.y)		
      writefloat out uv.x;		writefloat out uv.y		
      writefloat out uv2.x;		writefloat out uv2.y
     -- writebyte out (col.x*255); writebyte out (col.y*255)	
     -- writebyte out (col.z*255);writebyte out (col2.x*255)	
		--update  *127  as opengl can use 3 bytes for normal
		writebyte out ((norm.x * 127) as integer)
		writebyte out ((norm.z * 127) as integer)
		writebyte out (((-norm.y) * 127) as integer)
		writebyte out 0  --unused byte (padding)
      
    )--nextv
    
  )--writeMeshMdx

  
   -- returns a mesh made from multiple visible geometry in the scene
  fn getBulkMesh arr  =
  (
    local emesh --= Editable_mesh()
    local c
    local temp = 0
    local i, num ,obj
      
    --find the first non hidden mesh and set its geometry to emesh geometry
    --this is needed because if we try to attach a mesh to an empty one the texture coordinates end up rubbish
    /*
    temp = arr[1]
    
    --now set it to the geo of emesh
        c = snapshot temp --make a snapshot copy in c (we dont want to affect the original scene)
	  --  c = copy temp  -- copy seems to give errors with pivot
        converttomesh c
        resetxform c	--important line (fix1, fixes rotation)
   --todo -- not works well with parented obj 	 
		emesh.transform = copy temp.transform
        emesh.pivot = copy ( c.pivot )
        emesh.mat = c.mat			--material
        emesh.mesh = c.mesh 
        delete c
       -- move emesh (emesh.pivot) --fix3 now it finally works right
		 --emesh.rotation = temp.rotation --nah
    */
      num = arr.count
        emesh = snapshot arr[1]
	     converttomesh emesh
      for i = 2 to num do
        (
          obj = arr[i]
          
--              c = snapshot obj
			  c = copy obj
              converttomesh c
              resetxform c
              meshop.attach emesh c attachMat:#IDToMat 
        )--next obj
        
    emesh.backFaceCull = true
        
    emesh
  )--getbulkmesh end
  
  
	fn getVecMdxTag = 
	(
	  ret=#()
	  xret=#()
	  for h in helpers do
	  (	if (h.isHidden == false) then ( append ret h ) )
	  for g in geometry do
	  (	if (g.isHidden == false) then ( append ret g ) )
	  local i, num
	  num = ret.count
	  for i = 1 to num do
	  ( xret[i] = ret[i] )
	  
	  for h in ret do
	  (
		k = getuserprop h "tag"
		if (k!= undefined) then
		( xret[k] = h	)
	  )	  
	  xret	
	)--getVecMdxtag

	fn writeTag out vec = 
	(
		num = vec.count
		if (num>32) then (num=32)
		writelong out num
		
		local k = 0
		for h in vec do
			(
			   if (k<31) then 
				(
				   k+=1
				   pos = in coordsys world  h.pos            
				   rot =  in coordsys world  h.rotation   
			
				   writefloat out pos.x;  writefloat out pos.z;	 writefloat out (-pos.y)		
				   writefloat out rot.x;   writefloat out rot.z;   writefloat out (-rot.y); writefloat out rot.w
			   )--endif
			)--nexth
			
		for i = k to 31 do
		(
			writefloat out 0;		writefloat out 0;		writefloat out 0;
			writefloat out 0;		writefloat out 0;		writefloat out 0; writefloat out 1;		
		)--nextk

	)--writetag


	fn writeTagGuide  = 
	(

		vec = getVecMdxTag()
		num = vec.count
		if (num>32) then (num=32)
		out = openfile  (outName + "_tag.txt") mode:"wt"
		format "tags: % \n"  num to:out
		local k = 0
		for h in vec do
			(
			  	 format "% :: % \n" k h.name to:out
				k+=1
			)--nexth
	  flush out
	  close out

	)--writetag


	fn writeBulkMdx fname =
	(
	   if (useBaked.checked ) then ( w_bakedchan = 1 )
		else ( w_bakedchan = 0 )
		
		myVec = getVecMdx()
		  format "getVecMdx count %d " myVec.count
		if (myVec.count <= 0) then ( return 0 )
		em = getBulkMesh myVec		
		outName = dirName+myVec[1].name
		  outfile = fopen (outName+".mdx4") "wb"     
		sleep(0.1)
		  out = outfile
		local worldCord
		worldCord = true
		if (myVec.count == 1) then ( worldCord = false)
		  writeMeshMdx out em worldCord
		 fflush outfile
		 fclose outfile
		delete em  		
		
		/*
 	    tagVec = getVecMdxTag()
		  outfile = fopen (outName+".tag4") "wb"     
		  out = outfile
  		  writeTag out tagVec
		 fflush outfile
		 fclose outfile
		 */		
	)--writemdx

 on	saveMdxFrameZero pressed do
 (
   	  format "saveMdxFrameZero pressed.."
	   w_optSave = 1

	  	   if (useBaked.checked ) then ( w_bakedchan = 1 )
		else ( w_bakedchan = 0 )
	  
--    outfile = fopen "d:\\max\\export.mdx4" "wb" 
	 at time 0
	 (
	  outName = dirName+"export" --.mdx4"
	  writeBulkMdx outName
	 )--time
 )--savezero
 
 
 on saveMdx pressed do
  (
	  format "Savemdx pressed.."
	   w_optSave = 1

	  	   if (useBaked.checked ) then ( w_bakedchan = 1 )
		else ( w_bakedchan = 0 )
	  
--    outfile = fopen "d:\\max\\export.mdx4" "wb" 
	  outName = dirName+"export" --.mdx4"
	  writeBulkMdx outName
  )--savemdx
  
	fn writeFrame fname t = 
	(	at time t  (	 outName = dirName+"frame\\"+fname;	  writeBulkMdx fname	  )    )
  
	fn saveAnim fname st en =
	(  local k; k= 0;	 
		for i=st to en do 
	   (
		   if (k<10) then
		   ( writeFrame (fname+"0"+(k as string)) i )
		   else
		   ( writeFrame (fname+(k as string)) i )
			k+=1
		)  
	)--saveanim
	
  on saveFrame pressed do
  (
	  
	-- writeTagGuide()
	--  return;
	  
	  w_optSave = 0
	--maybe write raw instead?
	 writeFrame "skin" 0
	
	  
	  /*
	--gun
	--guntestx  
	  saveAnim "bored" 0 1
	  saveAnim "def" 0 1
	  saveAnim "altfire" 0 1
	  saveAnim "fire" 10 20
	  */
	--shotgunx
	  /*
	  saveAnim "bored" 0 1
	  saveAnim "def" 0 1
	  saveAnim "altfire" 30 50
	  saveAnim "fire" 10 20
	  saveAnim "reload" 60 90
	*/
	  saveAnim "anim" 1 60
	
	  /*
	  saveAnim "stand" 5 10
	  saveAnim "run" 15 34
	  saveAnim "hurt" 40 46
	  saveAnim "melee" 50 60
	  saveAnim "fire" 50 55
	  saveAnim "defeat" 65 80
	  */
	  
	  /*
	  --skelman
	  saveAnim "walk" 10 29
	  saveAnim "run" 40 59
	  saveAnim "stand" 70 80
	  saveAnim "defeat" 90 100
	  saveAnim "recover" 105 115
	  saveAnim "hurt" 120 128
	  saveAnim "hurtb" 120 128
	  saveAnim "fire" 140 150
	  saveAnim "aim" 139 140
	  saveAnim "melee" 160 170
	  saveAnim "meleeb" 160 170
	  saveAnim "reload" 0 2
	  saveAnim "taunt" 0 2
	  saveAnim "jump" 200 205
	  saveAnim "fall" 205 210
	  saveAnim "throw" 220 236
	  saveAnim "crouch" 180 185
	  saveAnim "stand" 185 190
	  */
	  

  )--saveframe
  
  
)--bulkroll

try  (   closeRolloutFloater mdx4Toolx )  catch ( )
global mdx4Toolx = newRolloutFloater "MD4 Tool" 350 400 50 50
addRollout mdxBulkRoll mdx4Toolx


