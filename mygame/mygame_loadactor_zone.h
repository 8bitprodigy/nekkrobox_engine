

#pragma once




static void setZoneBox(xActor * a, xZone * xz)
{
  a->xrad = (xz->max.x - xz->min.x) * 0.5f;
  a->yrad = (xz->max.y - xz->min.y) * 0.5f;
  a->zrad = (xz->max.z - xz->min.z) * 0.5f;
  a->cx = xz->min.x + a->xrad;
  a->cy = xz->min.y + a->yrad;
  a->cz = xz->min.z + a->zrad;
  a->wtag = xz->wtag;
  a->dtag = xz->dtag;
  a->wname = xz->name;
}//setzonebox


void loadActor_Zone(xZone * xz)
{
  xActor * a;

   
  if (xz->type == "trig")
  {  a = new xTrig();       setZoneBox(a,xz);     addAct(a);      setActName(xz->name, a->id); return; }
 
  if (xz->type == "trig_multi")
  {  a = new xTrigMulti();       setZoneBox(a,xz);     addAct(a);      setActName(xz->name, a->id); return; }
 
  if (xz->type == "ladder")
  {
      a = new xLadder();
       setZoneBox(a,xz);
       a->ori = xz->ori;
       a->wtag = xz->wtag;
     addAct(a);
    return;
  }//endif

  if (xz->type == "smokebox")
  { a = new xSmokeBox(); setZoneBox(a,xz); addAct(a); return; }
    
     
  if (xz->type == "caustic")
  { a = new xCaustic(); setZoneBox(a,xz); addAct(a); return; }

  if (xz->type == "redalert")
  { a = new xRedAlert(); setZoneBox(a,xz); addAct(a); return; }

  if (xz->type == "topwater" || xz->type == "flatwater" )
  {
    xWaterPlane * wa;
      wa = new xWaterPlane();
      if (xz->type == "flatwater") { wa->waveh = 0.0f; }
        wa->waveh = 0.0f; //for now all flatwater
      a = wa;
       a->xrad = (xz->max.x - xz->min.x) * 0.5f;
       a->yrad = (xz->max.y - xz->min.y) * 0.5f;
       a->zrad = (xz->max.z - xz->min.z) * 0.5f;
       a->cx = xz->min.x + a->xrad;;
       a->cy = xz->max.y; // + a->yrad;;
       a->cz = xz->min.z + a->zrad;;
       a->wname = xz->name;
     addAct(a);        
     setActName(xz->name, a->id);



    return;
  }//endif

/*
  if (xz->type == "smoke" || xz->type == "smokebox")
  {
    a = new xSmokeZone();
      setZoneBox(a,xz);
    addAct(a);
  }//endif
*/
  

       printf("\n zone type not defined: spec:[%s] type:[%s] \n", xz->spec.c_str(), xz->type.c_str());


/*
  a = new xTempZone();
    setZoneBox(a,xz);
  addAct(a);
*/
}//loadzone