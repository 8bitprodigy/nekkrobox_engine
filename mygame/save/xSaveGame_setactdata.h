

#pragma once



static void setActData(xActor * a, xSaveInfo * xs) 
{
  
  xs->setInt("skin", a->skin);
      
  xs->setFloat("cx", a->cx);  
  xs->setFloat("cy", a->cy);
  xs->setFloat("cz", a->cz);  
  
  xs->setFloat("vx", a->vx);  
  xs->setFloat("vy", a->vy); 
  xs->setFloat("vz", a->vz);
  
  xs->setFloat("xrad", a->xrad); 
  xs->setFloat("yrad", a->yrad); 
  xs->setFloat("zrad", a->zrad); 
  
  xs->setFloat("hp", a->hp);  
  xs->setFloat("armor", a->armor);

  xs->setInt("id",       a->id);
  xs->setInt("team",     a->team);
  xs->setInt("flags",    a->flags);
  xs->setInt("specType", a->specType);

  xs->setInt("group",     a->group);


  xs->setBool("dead", a->dead);
  xs->setBool("visible", a->visible);
  xs->setBool("asleep", a->asleep);

  xs->setBool("canJump", a->canJump);
    
  xs->setFloat("ang", a->ang); 
 
  xs->setInt("reload",    a->reload); 
  xs->setInt("fireTime",    a->fireTime); 
  xs->setFloat("dmg", a->dmg); 
  xs->setInt("dmgTime",    a->dmgTime); 

  xs->setFloat("gx", a->gx);
  xs->setFloat("gy", a->gy);
  xs->setFloat("gz", a->gz);

  xs->setFloat("nx", a->nx);
  xs->setFloat("ny", a->ny);
  xs->setFloat("nz", a->nz);
  xs->setFloat("na", a->na);
  

 // xs->setInt("drawMir",    a->drawMir); 
  xs->setFloat("drawOffy", a->drawOffy);
  xs->setInt("drawPass",    a->drawPass); 
      
  xs->setInt("targid",    a->targid); 
  xs->setInt("ownerid",    a->ownerid); 

  //xs->setInt("boxid",    a->boxid); 

  xs->setInt("overWarp",    a->overWarp);   
  xs->setInt("mtag",    a->mtag); 
  
  xs->setInt("cmd",    a->cmd); 
  xs->setInt("wait",    a->wait); 
  xs->setInt("state",    a->state); 

  xs->setInt("wallhit",    a->wallhit); 
  xs->setInt("matter", a->matter);

  xs->setFloat("rgba0", a->rgba[0]);
  xs->setFloat("rgba1", a->rgba[1]);
  xs->setFloat("rgba2", a->rgba[2]);
  xs->setFloat("rgba3", a->rgba[3]);

  xs->setFloat("rgbax0", a->rgbax[0]);
  xs->setFloat("rgbax1", a->rgbax[1]);
  xs->setFloat("rgbax2", a->rgbax[2]);
  xs->setFloat("rgbax3", a->rgbax[3]);

  xs->setStr("wstr", a->wstr);

  xs->setInt("wtag", a->wtag);
  xs->setInt("dtag", a->dtag);

  xs->setStr("wname", a->wname);
   xs->setQuat("mori",  a->mori);
   xs->setVec3f("mpos", a->mpos);

  xs->setFloat("scale", a->scale); 
 

  xs->setQuat("ori",  a->ori);
  xs->setVec3f("pos", a->pos);

 // xs->setQuat("wori",  a->wori);
 // xs->setVec3f("wpos", a->wpos);
  //xs->setInt("parentId", a->parentId); 

  
  xs->setInt("onActorId", a->onActorId); 
  xs->setInt("onMoverId", a->onMoverId); 
  xs->setFloat("crad", a->crad); 
  //xs->setFloat("yheight", a->yheight); 

  xs->setInt("mgroup", a->mgroup); 


  xs->setFloat("punchx", a->punchx); 
  xs->setFloat("punchy", a->punchy); 
  xs->setFloat("punchz", a->punchz); 

  xs->setFloat("yaw", a->yaw); 
  xs->setFloat("pitch", a->pitch); 
  xs->setFloat("walkFrame", a->walkFrame); 

    xs->setFloat("curFrame", a->curFrame);
    xs->setFloat("startFrame", a->startFrame);
    xs->setFloat("endFrame", a->endFrame);
    xs->setFloat("animSpeed", a->animSpeed);
  
    xs->setBool("animDone", a->animDone);

  xs->setBool("defeat", a->defeat);
  xs->setBool("gibbed", a->gibbed);
  xs->setBool("forceSamp", a->forceSamp);

   xs->setInt("onFireId", a->onFireId); 

   xs->setInt("value", a->value); 

//  xs->setInt("puppetId", a->puppetId); 

 // xs->setInt("parentid", a->parentid); 

}//setactdata


