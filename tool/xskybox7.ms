

--skybox macro
--assumes that view point is [0,0,0]

Rollout xskyRoll "Skybox tool 7"
(
  group "Size (x6) "
  (
    radiobuttons radioSize labels:#("128","256","512","1024","2048","4096") default:2
  )

  button btnMake "Render skybox"
  progressBar pbProgress "" value:0 
  label saveInfo " saved to d:\max2\sky\ "
	
    
        

  fn drawScene cam filenam =
  (
    local dw = 256
    local dh = 256
          
    local ms
      ms = ( 2 ^ (6+radioSize.state) )
      
    dw = ms
    dh = ms

    asp = dw / dh
    render camera:cam outputfile:filenam outputwidth:dw outputheight:dh pixelaspect:asp quiet:true vfb:false 

  )--draw

  --todo -- because of how alternativa has different coordinates
  --need a way to change the angles for correct skybox?
  -- nah its something with alternativa i guess

  --clearlistener()

  fn renderBox =
  (
    c = freecamera()

      pngio.setType #true24
      pngio.setAlpha true
      pngio.setInterlaced false
    
       
    makeDir @"d:\max2\sky\" all:false

       
    dir = "d:\\max2\\sky\\"
    pre = "sky_"
    --pre = "chrome_"
    pictype = ".png"
    fname = ""
    
    pbProgress.value = 0

    --important
    -- set field of view of camera
    c.fov = 90

    --down
    c.rotation = eulerangles 0 0 0
    fname = dir+pre+"dn" + pictype
    drawScene c fname
    pbProgress.value += 100/6 
    
    --up
    c.rotation = eulerangles -180 0 0
    fname =dir+pre+"up" + pictype
    drawScene c fname
    pbProgress.value += 100/6 

    --front
    c.rotation = eulerangles -90 0 0
    fname =dir+pre+"ft" + pictype
    drawScene c fname
    pbProgress.value += 100/6 

    --right
    c.rotation = eulerangles -90 90 0
    fname = dir+pre+"rt" + pictype
    drawScene c fname
    pbProgress.value += 100/6 

    --back
    c.rotation = eulerangles -90 180 0
    fname = dir+pre+"bk" + pictype
    drawScene c fname
    pbProgress.value += 100/6 

    --left
    c.rotation = eulerangles -90 270 0
    fname = dir+pre+"lt" + pictype
    drawScene c fname

    delete c

    pbProgress.value = 100 

  )--rendbox


    on btnMake pressed do
    (
      renderBox()
    )--btnrender
    
)--skyboxtool


try  (   closeRolloutFloater  xskyTool )  catch ( )
global xskyTool = newRolloutFloater "skyTool" 400 200 50 20

addRollout xskyRoll xskyTool rolledUp:false