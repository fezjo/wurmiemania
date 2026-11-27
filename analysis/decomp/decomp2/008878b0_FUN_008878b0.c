// 008878b0 FUN_008878b0 size=429

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008878b0(int param_1,char param_2)

{
  glPushAttrib();
  glDisable();
  glEnable();
  if (param_2 != '\0') {
    glEnable();
    glEnable();
    glBlendFunc();
    glLineStipple();
  }
  glLineWidth();
  FUN_0086ed14(*(int *)(param_1 + 0x5c));
  glColorMaterial();
  glEnable();
  glColor4fv();
  glBegin();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glEnd();
  glBegin();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glEnd();
  glPopAttrib();
  return;
}

