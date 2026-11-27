// 00893b5c FUN_00893b5c size=526

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00893b5c(int param_1,undefined4 param_2,float *param_3)

{
  int iVar1;
  float *pfVar2;
  float *pfVar3;
  float local_2c [4];
  float local_1c [4];
  
  pfVar2 = local_2c;
  iVar1 = 3;
  pfVar3 = local_1c;
  do {
    *pfVar2 = *param_3 * *(float *)(param_1 + 0x4c);
    *pfVar3 = param_3[1] * *(float *)(param_1 + 0x4c);
    pfVar3 = pfVar3 + 1;
    pfVar2 = pfVar2 + 1;
    param_3 = param_3 + 4;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  glBegin();
  glVertex3fv();
  glColor4f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glVertex3f();
  glEnd();
  return;
}

