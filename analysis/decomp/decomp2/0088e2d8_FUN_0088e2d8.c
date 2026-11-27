// 0088e2d8 FUN_0088e2d8 size=216

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088e2d8(int *param_1,int param_2)

{
  int iVar1;
  
  if ((param_1[0x26] != 0) && (param_1[0x27] != 0)) {
    FUN_0086eb54(*(int *)(param_2 + 0x5c),0x408,0x1b02);
    glPushAttrib();
    if (*(float *)(param_1[0x29] + 0x24) != _DAT_0088e3b0) {
      glEnable();
      glBlendFunc();
    }
    if ((*(byte *)(param_1 + 0x2a) & 1) != 0) {
      glDisable();
    }
    FUN_0088db50((int *)param_1[0x26],param_2,param_1[0x27],'\0',(float *)0x0);
    glPopAttrib();
  }
  iVar1 = FUN_0087d104((int)param_1);
  if (0 < iVar1) {
    iVar1 = FUN_0087d104((int)param_1);
    (**(code **)(*param_1 + 0x6c))(param_1,0,iVar1 + -1,param_2);
  }
  return;
}

