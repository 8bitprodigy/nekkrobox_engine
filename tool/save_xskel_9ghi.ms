

/*
 - usage select model with a skin
 - run script (ctrl-e  or evaluate all)
*/


--just an export script anyway
undo off

--i dont rmember what happened but this is no longer used 
--global w_onlysel = 0 

--bone data

global vecBone = #()
--hack 
global normLookup = #()

global w_bakedchan = 0
global w_optSave = 0


struct xsurf ( start, num, matid )

global vecSurf = #()

struct xtri ( index, matid )

global vecTri = #()

fn compTri v1 v2 =
( 	if (v1.matid < v2.matid) then ( -1 ) else ( 1 ) )--comptri

--global saveName = "export"

--struct sbvert ( numweight,  vecid,  vecweight ) 
struct xbone (bn, dp, ix)

fn compBone v1 v2 =
(
	if (v1.dp < v2.dp) then ( -1 )
	else if (v1.dp > v2.dp) then ( 1)
	else ( 0 )
)--comp


fn getBones mdl =
(
	local i, sk, numbone, bon, d, par
	
	vecBone = #()
	sk = undefined
	sk = mdl.modifiers[#skin]
	
	if (sk == undefined) then
	(
			format "[xskel_export]  no skin modifier on model % \n " mdl
			return false
	)--endif
	
	select mdl
	SetCommandPanelTaskMode mode:#modify
	ModPanel.SetCurrentObject sk
	
	numbone = skinops.getnumberbones sk

	
	--NEW collect most bones in the hiearchy (outside of skin modifier)
	--or at least those related to us
		local vece, pe
		vece = #()
		for i = 1 to numbone do
		(
			nam = skinops.getbonename sk i 1
			bon = getnodebyname nam
			if (isvalidnode bon) then (append vece bon)
		)--nexti
		
	  setCommandPanelTaskMode mode:#create
		
        --NEW -- add bones not in skin modifier 
        -- (helpers and such)
      
      -- update -- for new autoexport 
      -- only add if parent bone present 
      w_onlysel = 1             
            
        for g in geometry do
        (
                
                      noex = getuserprop g "noexport"
                      if (noex == 1) then noex = true
                      else noex = false
                        
              if (g != mdl and noex == false) then 
              (
                  if (w_onlysel == 1 and g.isSelected == false ) then 
                  (  format "not selected % \n" g.name )
                  else if (g.isHidden == false) then 
                  (
                            if (g.modifiers[#skin] == undefined) then
                            (
                                pe = finditem vece g 
                                if (pe == 0) then (append vece g)
                            )--endif5
                  )--endif3
              )--endif
        )--nextg 

		
        numbone = vece.count  
    
    
    --find parent of all bones 
		for i = 1 to numbone do
		(
			bon = vece[i]
			par = bon.parent
			while (par != undefined) do
			(
				pe = finditem vece par
				if (pe == 0) then ( append vece par)
				par = par.parent
			)
		)--nexti
    
    
    
    
    
		
		format "vece % \n" vece
		
	numbone = vece.count
	for i = 1 to numbone do
	(
		--nam = skinops.getbonename sk i 1
		--bon = getnodebyname nam
		bon = vece[i]
		
		--note -- converting into C++ array pos when defining the new id
		setuserprop bon "skel_bid" (i-1)
		
			par = bon.parent
			d = 0
			while (par != undefined) do
			(
				d += 1
				par = par.parent
			)--wend
		
			--format "bone: %  d: % \n" bon d
		vecBone[i] = xbone bon (copy d) (copy i)
	)--nexti
	
	qsort vecBone compBone

	for i = 1 to numbone do
	(
		bon = vecBone[i].bn
		setuserprop bon "skel_bid" (i-1)
		
	)--nexti
		
	return true
)--getbones


--return is supposed to be slow but for now who cares
-- (dont fix until broken)
--parameter is vecBone array
fn getBoneHand bindex vec =
(
	local i, b, num, nid

	num = vec.count
	
	for i = 1 to num do
	(
		b = vec[i]
		if (bindex == b.ix) then
		( 
			i = num
			
			nid = getuserprop b.bn "skel_bid"
			--format "nid % \n" nid
			--new id is pretty much the same as the skin id
			--but just in case we use the new id anyway 
			
			return nid
			--return b.bn.handle
		)
	)--nexti
-1
)--getbonehand







--todo -- anim save and bone saving should be in the same script (add menu or something)
--todo -- maybe at time should be outside of this
fn writeFrame bonegeo out  =
(
	local pos, rot, sca, par	
	local mtx, pmtx, bid
	local stx
    
	--todo -- so far only tested with biped
	--not sure if all bones are exported correctly 
	
	--at time fr
	--(
		
		if (exskin == 1) then
		(
				if (classof bonegeo == Biped_Object )	then
				(
					pos = biped.gettransform  bonegeo #pos
					rot = biped.gettransform  bonegeo #rotation
					sca = biped.gettransform  bonegeo #scale
					rot.x = -rot.x;					rot.y = -rot.y;					rot.z = -rot.z
				) 
				else
				(
					--ok so now what
					pos = in coordsys world  bonegeo.pos			
					rot = in coordsys world  bonegeo.rotation					
					sca = in coordsys world  bonegeo.scale			
                    stx = bonegeo.stretchTM
                    sca *= stx.scale
					--seems this one is needed for non-biped as well (who knew)
					rot.x = -rot.x;					rot.y = -rot.y;					rot.z = -rot.z
				)--endif
		)
		else
		(
			--format "EXPORTING TEST \n"
			
			--http://www.gamedev.net/topic/572682-maxscript-retrieving-bone-transformation-help-anyone/
			
			if (bonegeo.parent == undefined) then			(		mtx =  bonegeo.transform			)
			else (		pmtx = inverse ( bonegeo.parent.transform); 	mtx = ( bonegeo.transform) * pmtx		)
            stx = bonegeo.stretchTM
            mtx = mtx * stx;
      
			--inverse rotation -- now its ok but upside down (??)
			--so what to do now (?)
			pos = copy mtx.translationpart;			rot = copy ( inverse mtx).rotationpart;			sca = copy mtx.scalepart 
		  -- format "export scale % \n" sca 
		)--endifexskin	
		
		/* --update: the skin is now put together in the engine itself
       --inverted skin
		if (exskin == 2) then
		(
			mtx = inverse bonegeo.transform;			pos = copy mtx.translationpart
			rot =  copy ( inverse mtx).rotationpart;			sca = copy mtx.scalepart 
		)--exskin		*/
	--)--time
	
  --export is in opengl coordinates
    rot = normalize rot
  

    
    --write pos
      writefloat out pos.x;      writefloat out pos.z;      writefloat out -pos.y
     
    --write rotation
      writefloat out rot.x;      writefloat out rot.z;      writefloat out -rot.y;      writefloat out rot.w
      
    --write scale
      writefloat out sca.x;      writefloat out sca.z;      writefloat out sca.y

)--writeframe


fn realMinMax g = 
(
	m = snapshot g
	converttomesh m
	
	local retmin, retmax
	local trans
	
	trans = m.transform
	retmin = point3 999999 999999 999999
	retmax = point3 -999999 -999999 -999999
	
	numface = meshop.getnumfaces m
	
	for i = 1 to  numface do
    (
      f = getface m i
	  for v = 1 to 3 do
      (
        pos = in coordsys trans  getvert m f[v]
			if (retmin.x > pos.x) then ( retmin.x  = pos.x )
			if (retmin.y > pos.y) then ( retmin.y = pos.y )
			if (retmin.z > pos.z) then ( retmin.z = pos.z )
			if (retmax.x < pos.x) then ( retmax.x  = pos.x )
			if (retmax.y < pos.y) then ( retmax.y = pos.y )
			if (retmax.z < pos.z) then ( retmax.z = pos.z )
		
	  )--nextv
	)--nexti
	
	delete m
	
	#(retmin, retmax)
)--realminmax


fn writeBox bonegeo out =
(
	
		--write local min max (skin only)
--	kmin = in coordsys local bonegeo.min
--	kmax = in coordsys local bonegeo.max
--	kmin = in coordsys bonegeo.transform bonegeo.min
--	kmax = in coordsys bonegeo.transform  bonegeo.max

	v = realMinMax bonegeo
	kmin = v[1]
	kmax = v[2]

	writefloat out kmin.x;	 writefloat out kmax.z;	 writefloat out (-kmin.y)	
	 writefloat out kmax.x;	 writefloat out kmin.z;	 writefloat out (-kmax.y)
)--writebox


fn writeBonesBin out =
(
	local f, i, bon, numbone, parid, bonegeo
  
	numbone = vecBone.count

  for i = 1 to numbone do
	(
		bon = vecBone[i]
			
		bonegeo = bon.bn
		
		if (bonegeo.parent == undefined) then ( parid = -1 )
		else (	parid = getuserprop (bonegeo.parent) "skel_bid"	)
		
		bid = getuserprop bonegeo "skel_bid"
		
		-- id, parent id, depth 
		writelong out bid
		writelong out parid
		writelong out bon.dp

		--pos rot scale
		at time 0
		(   
			writeFrame bon.bn out
			writeBox bon.bn out
	    )
		
   )--nexti
	
)--writebonebin

--i hope we are passing pointers, i  really do
fn getPpos pos uv uv2 vecVert vecUv vecUv2 =
(
	local i, num
	
	num = vecVert.count
	
	for i = 1 to num do
	(
		if (vecVert[i] == pos) then
		(
			if (vecUv[i] == uv and vecUv2[i] == uv2) then ( return i )
		)
	)

-1			--return value if not found
)--getppos



struct svertup( index, pos, norm )

-- i wrote this thing long ago and even forgot it exists
-- and attempted to write it again
fn getVertLookUp mdl t_ =
(
	local i, m, numface, numvert
	local ppos, puv, puv2, mf, mf2
	local found, f, trans , v
	local veclook, vecuv, vecuv2, vecvert, vecnorm, vecindex, vectemp
	local it
	
	veclook = #();	vecuv = #();	vecuv2 = #();	vecvert = #();	vecnorm = #();	vecindex = #();	vectemp = #()

	it = 0
	
    at time t_
    (
      --m = copy mdl
      m = snapshot mdl
    )
    
	m.name = uniquename "export"
	converttomesh m

	trans = m.transform
	
	numface = meshop.getnumfaces m
	numvert = meshop.getnumverts m

	if  ((meshop.getMapSupport m 1) == false)  then(	meshop.defaultMapFaces m 1	)
	if  ((meshop.getMapSupport m 2) == false)  then	(	meshop.defaultMapFaces m 2	)


	for i = 1 to  numface do
	(
		f = getface m i
		mf = meshop.getmapface m 1 i 
		mf2 = meshop.getmapface m 2 i 
		
		for v = 1 to 3 do
		(
			pos = in coordsys trans  getvert m f[v]
			uv = meshop.getmapvert m 1 mf[v]
			uv2 = meshop.getmapvert m 2 mf2[v]
			--norm =  getNormal m f[v]
			norm = (meshop.getfacernormals m i)[v]

			found = 0		
      
      --quick check
        ppos = findItem vecVert pos
        if (ppos != 0) then
        (
          ppos = getPpos pos uv uv2 vecVert vecUv vecUv2
          if (ppos > 0) then ( found = 1 )
        )


			if (found == 0) then
			(
				append vecVert pos; append vecUv uv; 	append vecUv2 uv2;	append vecNorm norm
				append vecIndex it
				it += 1
			)
			else (	append vecIndex ppos	)
			
		)--nextv
	)--nexti
	
	
	for i = 1 to numvert do
	(
		pos = in coordsys trans getvert m i
		append vecTemp pos
	)--nexti

	num = vecVert.count
	for i = 1 to num do
	(
      k = (finditem vecTemp vecVert[i])
		--append vecLook (finditem vecTemp vecVert[i])
      -- append vecLook ( svertup k vecVert[k] vecNorm[k]  )
       append vecLook ( svertup k vecVert[i] vecNorm[i]  )
	)--nexti

	
	delete m
	
vecLook	
)--getlookup


/*
--only a reference now
fn writeVertLookUp vec =
(
out = openfile  "d://max/vertlook.vlu" mode:"wt"
 format "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" to:out
  num = vec.count;  format "<vertlook  numvert=\"%\">\n" num to:out
	--remember max indexing starts at 1	--anything else sensible starts at 0
  for i = 1 to num do (  g = vec[i];  format "  <vert id=\"%\"  />\n" (g-1) to:out )--nexti
  format "</vertlook >\n" to:out
  flush out; close out
)--writevertlookup
*/



-- mesh - geometry 
-- veg - veclookup
-- out - binary outfile
-- skinframe - frame on timeline used as skin pose 
fn writeSkinBin mesh vec out skinframe =
(
  local numbone, numvert, xmode
	local sk, v, m, w, rw, bid, num, bhand
	local vecLookup
  vecLookup = vec
  
  sk = undefined
	sk = mesh.modifiers[#skin]
	
	if (sk == undefined) then
	(	format "no skin modifier on model % \n " mesh; 	return false )--endif

  select mesh
	SetCommandPanelTaskMode #modify
	ModPanel.SetCurrentObject sk

	numbone = skinops.getnumberbones sk
	numvert = vecLookup.count
	
	format "writebin numbone % numvert % \n" numbone numvert
  
  xmode = 0 --mesh
--	if ( (getclassname mesh) == "Editable Poly") then ( xmode = 1 ) --poly
  
  
  at time skinframe
  (
 	 num = vecLookup.count
 	  for rw = 1 to num do
		(
			v = vecLookup[rw]
			
      numbone = skinops.getvertexweightcount sk v.index
      if (numbone > 4) then ( numbone = 4 ) --todo warning
			
      --new -- just prestore it all 
    --  struct svertup( index, pos, norm )
      
	--		if (xmode == 0) then
	--		(	pos = in coordsys world getvert mesh v )
--			else ( pos = in coordsys world polyop.getvert mesh v )
			
	 -- add an edit mesh to the stack to export normals
	-- polyop doesnt support vertex normals (wtf)
	--for now get an error
          -- 	if (xmode == 0) then
		--	(	norm = getNormal mesh v )
		--	else 	(	norm = getNormal mesh v )
			-- else ( norm = [0,0,0] )
			
			--also need rnormal
      --but for this we need to know which tri the vertex belongs..
			--	norm = (meshop.getfacernormals mesh v)[v]
      
        pos = v.pos 
        norm = v.norm 
			
				writefloat out pos.x
				writefloat out pos.z
				writefloat out -pos.y
        
				writefloat out norm.x
				writefloat out norm.z
				writefloat out -norm.y
      
				writelong out numbone
      
				for m = 1 to numbone do
				(
					bid = skinops.GetVertexWeightBoneID sk v.index m
					bhand = getBoneHand bid vecBone
					writelong out bhand          
				)--nextm
				for m = numbone to 3 do (  writelong out 0  )
        
				for m = 1 to numbone do
				(
					w = skinops.getvertexweight sk v.index m
					writefloat out w
				)
				for m = numbone to 3 do (  writefloat out 0.0  )
        
		)--nextrw
	)--at

/*
struct xSkVert
{
  gamex::cVec3f pos;
  int numbone;
  int bone[4];
  float weight[4];
};//skvert
*/  
/*
new format with normals 
struct xSkVertx
{
  gamex::xVec3f pos;
  gamex::xVec3f norm;
  int numbone;
  int bone[4];
  float weight[4];
};//skvertx
*/
)--writeskinbin



--todo -- [filename] and [object to export] as parameter 
fn saveSkel =
(
  --try
		
    g = selection[1]
	if (g == undefined) then ( return 0 )
    if ( getBones(g) ) then
    (      
          --fname = "export" 
      fname = g.name
          fname = ("d://max2/mesh/"+fname+".xskb") 
          
          local out = fopen fname "wb"
             --  "MDX003_2013";
  --        skid = "SKELBINF003"; -- +/0
          skid = "SKELBINF004"; -- +/0
      --binf003 -- save min max per bone
            writestring out skid
          numbone = vecBone.count
            writelong out numbone --number of bones
          vecLookup = getVertLookUp g 0;  	numvert = vecLookup.count
            writelong out numvert --number of skin vertices
            
          --reserved 16bytes
            writelong out 0;      writelong out 0;      writelong out 0;      writelong out 0
        
          writeBonesBin out
          writestring out "SKINPAR" -- +/0  == 8 bytes
          writeSkinBin g vecLookup out 0
          
        fflush out
        fclose out
      
      
      out = openfile  ("d://max2/mesh/"+(g.name)+"_skelname.txt") mode:"wt"
      local k = 0
      for b in vecBone do
      (				
       --format "% :: % :: % \n" k ((pow 2 k) as integer) b.bn.name to:out
       format "% :: % \n" k  b.bn.name to:out
       k+=1
      )--nextb
      
        flush out
      close out
          
          
      a = getnodebyname "hidden_animobj"
      if (a != undefined) then
      (
          out = openfile  ("d://max2/mesh/"+(g.name)+"_anim.script") mode:"wt"
        
            vec = execute (getuserprop a "vecanim")
           num = vec.count / 4
            local notdone = true
            local ret = #()
            for i = 1 to num while notdone do
            (
                k = (i-1)*4 + 1
              --  format "% \n" vec[k]
                --SETANIM xakimbo_stand      5  15 0.5
                format "SETANIM %_%    % % % \n" g.name vec[k] vec[k+1] vec[k+2] vec[k+3] to:out
            )--nexti
          
          format "\n" to:out

        
          k = 0
          for b in vecBone do
          (				
                 if (findstring b.bn.name "head" != undefined) then
                 ( format "SETHEADID % % \n" g.name k    to:out    )
                 else if (findstring b.bn.name "rib" != undefined) then
                 ( format "SETRIBID % % \n" g.name k    to:out    )
                 else if (findstring b.bn.name "muzzle1" != undefined) then
                 ( format "SETMUZZLEID % % \n" g.name k    to:out    )
                 else if (findstring b.bn.name "muzzle2" != undefined) then
                 ( format "SETMUZZLE2ID % % \n" g.name k    to:out    )
                  else if (findstring b.bn.name "gun1" != undefined) then
                 ( format "SETGUNID % % \n" g.name k    to:out    )
                     else if (findstring b.bn.name "gun2" != undefined) then
                 ( format "SETGUN2ID % % \n" g.name k    to:out    )
                 
                 -- center bone -- ignore hit 
                 if (findstring b.bn.name "center" != undefined) then
                 ( format "SETSKELSPEC % % 1 \n" g.name k    to:out    )
                                             
           k+=1
          )--nextb
              
          flush out
          close out
      )--endif  
        
    )--endif

)--saveskeleton





-- ANIM --

--binary format
fn saveAnim fname mesh startframe endframe =
(	
	local i,f,k
	
	--max select none 
  setCommandPanelTaskMode mode:#create

  if ( getBones(mesh) ) then
  (
      numbone = vecBone.count
      numframe = (endframe - startframe)+1 --so in max 0 is a frame too and 100 is a frame too
    
      outfile = fopen fname "wb"
      out = outfile
      
      fileid = "BAX003_2013"
      writestring out fileid
      
      writelong out numbone;      writelong out numframe
      
      --reserved 16bytes
      writelong out 0;      writelong out 0;      writelong out 0;      writelong out 0
      
        for f = startframe to endframe do
        (
          at time f
          (
            for i = 1 to numbone do
            (
              bon = vecBone[i]
              writeFrame bon.bn out
            )--nexti
          )--time
        )--nextf
        
    fflush outfile
    fclose outfile
	)--endif	
	
)--exportanim


--MESH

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
    local mt, surf 
    
    
    vecTri = #()  --global 
	vecSurf = #() --global
    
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
      else ( format "inworld false % \n" m )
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
      
      mt = xtri [1,1,1] -1
      
      mt.matid = getFaceMatID m i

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
          mt.index[v] = it
          it += 1
        )
        else
        (
          append vecIndex ppos	
          mt.index[v] = ppos
        )
                
      )--nextv
      --format "mt % \n" mt.index
      append vecTri mt
    )--nexti
    
    delete m
    
    
    
    --sort triangles by surface
        qsort vecTri compTri 
	
	    num = vecTri.count
			k = 1
			for i = 1 to num do
			(			
				a = vecTri[i]
				--format "tri %   k % \n" a.index k
				  vecIndex[k+0] = a.index[1]
				  vecIndex[k+1] = a.index[2]
				  vecIndex[k+2] = a.index[3]
				k += 3
			)--nexta 
			
        num = vecTri.count
        a = vecTri[1]
        startTri = 1
	    numTri = 1
        for i = 2 to num do
        (
          if (a.matid != vecTri[i].matid or i == num) then
          (
			  if (i==num) then (numTri += 1 )
            surf = xsurf  startTri numTri a.matid
            append vecSurf surf 
            a = vecTri[i]
   		      startTri = i
			  numTri = 0
			  format "surf % %  %\n" (surf.start-1) surf.num surf.matid
          )
		  numTri += 1
        )--nexti
        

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

  fn writeSurfData g = 
  (
	  out = openfile  ("d://max2/mesh/"+(g.name)+"_surfinfo.txt") mode:"wt"
      local k = 0
      for v in vecSurf do
      (				
       --format "% :: % :: % \n" k ((pow 2 k) as integer) b.bn.name to:out
       format "% :: s:%  n:%  id:% \n" k  (v.start-1)  v.num  (v.matid-1) to:out
       k+=1
      )--nextb
      
        flush out
      close out
	  
  )--writesurfdata
  
 fn saveMdxFrameZero =
 (
     
     if (selection.count <= 0) then ( return 0; )
     
      w_optSave = 1
      w_bakedchan = 0
     
	  --	   if (useBaked.checked ) then ( w_bakedchan = 1 )
	--	else ( w_bakedchan = 0 )
	  
--    outfile = fopen "d:\\max\\export.mdx4" "wb" 
	 at time 0
	 (
         g = selection[1]
        local outname
		outName = "d:\\max2\\mesh\\"+g.name+".mdx4"
        outfile = fopen (outName) "wb"     
 		  writeMeshMdx outfile g false
		 fflush outfile
		 fclose outfile
		 
		 writeSurfData g
	 )--time
 )--savezero
 
 
--AUTOEXPORT

fn autoExport = 
(
    format "Autoexport start \n"
    local vec
    local fname
    local fstart, fend
    
    vec = #()
    
    for g in geometry do 
    (
        sk = g.modifiers[#skin]
        
        if (sk != undefined) then
        (
            append vec g
        )--endif        
    )--nextf

    for g in vec do
    (        
        select g
        saveSkel()

        --using max range by default
        fname = "d://max2/mesh/" +g.name + "_anim" + ".xska"
        
        fstart = animationrange.start
        fend = animationrange.end

        saveAnim fname g fstart fend  
        
        saveMdxFrameZero()
    )--nextg
    
    format "Autoexport end \n"
    
)--autoexport





-- MAIN --


Rollout xSkelRoll "xSkel exporter v6.17"
(
    
  group "autosave"
  (
    button btnAutoExport "AutoExport"
  )

  group "Skel (.xskb)"
  (
    button btnSaveSkel "Save skeleton (select mesh with skin)"
    -- checkbutton btnSaveSelSkel "[selected only]" checked:false tooltip:"Only save skel of selected mesh"
  )
  
  group "Anim (.xska)"
  (
    button btnSaveAnim "Save animation"
   -- edittext edtPrefix "Prefix: " text:"export_" fieldWidth:70 height:17  
    --edittext edtAnim "Animname: " text:"anim" fieldWidth:70 height:17
    spinner spinStart "Frame1 :" range:[0,1024,0] type:#integer across:3
    spinner spinEnd "Frame2 :" range:[0,1024,100] type:#integer
    button btnSetRange "Max range"
  )
  
  --tags, anim ranges etc
  group "Anim Script (.script)"
  (
      button btnSaveScript "Save script"
  )
  
  group "Mesh (.mdx4)"
  (
    button btnSaveMeshZero "Save .mdx4 frame 0 (skin frame) "
  )
  
  group "topoly"
  (
   button btnTopoly "topoly" across:2
  button btnTcbRot "fix sel to tcb cont"
  )
  
  
    on btnTcbRot pressed do 
  (
	  for g in selection do
	  (
		g.rotation.controller = tcb_rotation()	  
	  )
  )--ontbtn
  
  
	on btnTopoly pressed do 
    (
        a = selection[1]
        if (a!=undefined) then
        (   converttopoly a )
    )--topoly

  -- big editbox for multiple anims
  -- save it in some global object
  -- its for expert use only
  -- button for export expert or something
  -- #("anim",0,20,  )
  -- string to array with maxscript black magic:
  -- myArray = execute string
  -- array to string:
  -- myString = myArray as string
  
   on btnAutoExport pressed do
   (
        autoExport();
   )--btnautoexport
 
   on btnSaveMeshZero pressed do 
   (
       saveMdxFrameZero(); 
   )
  
  -- todo -- editbox or sliders or whatever to set up animations for export
  -- maybe some way to save global values on what to export etc
  
  on btnSaveSkel pressed do
  (   
	 -- if (btnSaveSelSkel.checked ) then ( w_onlysel = 1 )
	--	else ( w_onlysel = 0 )
	  
	--saveSkel(); 
	  
   -- try
		(   saveSkel();   print "Saved!"  )
    --catch (format "*** % ***\n" (getCurrentException()))
  )--btnskel
  

  
  on btnSetRange pressed do
  (
	  spinStart.value = animationrange.start
	  spinEnd.value = animationrange.end
  )--setrange
  
  on xSkelRoll open do 
  (
	  spinStart.value = animationrange.start
	  spinEnd.value = animationrange.end
  )--onopen
  
  on btnSaveAnim pressed do
  (
    local g, sf, ef, fname
     try
	  (   
      g = selection[1]
      if (g != undefined) then
      (
		--fname = "d://max2/" +edtPrefix.text + edtAnim.text + ".xska"
		fname = "d://max2/mesh/" +g.name + "_anim" + ".xska"
        sf = spinStart.value
        ef = spinEnd.value
        saveAnim fname g sf ef  
      )
    print "Saved!"  
    )
    catch (format "*** % ***\n" (getCurrentException()))
  )--btnanim
  
)--skeltool



try  (   closeRolloutFloater xSkelTool )  catch ( )
global xSkelTool = newRolloutFloater "xSkel Tool" 350 400 50 50
addRollout xSkelRoll xSkelTool



/*
 edittext eName "Name: " fieldWidth:70 height:17 across:3
  button addKey "Add key"
	button removeKey "Rem key"
  listbox listKey "Key" items:#("empty") selection:1 readOnly:false align:#Righ
  button btnSortKey "Sort keys"
*/


