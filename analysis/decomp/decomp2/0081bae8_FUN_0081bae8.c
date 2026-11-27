// 0081bae8 FUN_0081bae8 size=220

void FUN_0081bae8(int *param_1,int *param_2,undefined4 param_3,uint param_4,int param_5)

{
  int iVar1;
  int extraout_EDX;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStackY_34;
  uint local_18;
  
  if ((param_5 == 0) && (param_4 == 0)) {
    uStackY_34 = 0x81bb0d;
    FUN_0081b86c(param_2,param_2,param_3,0,0);
    param_4 = (**(code **)*param_2)();
    param_5 = extraout_EDX;
  }
  if (param_5 == 0) {
    if (param_4 < 0xf001) {
LAB_0081bb41:
      local_18 = param_4;
      goto LAB_0081bb47;
    }
  }
  else if (param_5 < 1) goto LAB_0081bb41;
  local_18 = 0xf000;
LAB_0081bb47:
  iVar1 = FUN_0080273c(local_18);
  uStackY_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_34;
  do {
    if ((param_5 == 0) && (param_4 == 0)) {
      *in_FS_OFFSET = uStackY_34;
      FUN_0080275c(iVar1);
      return;
    }
    if ((int)local_18 >> 0x1f == param_5) {
      if (param_4 <= local_18) goto LAB_0081bb79;
LAB_0081bb74:
      uVar2 = local_18;
    }
    else {
      if ((int)local_18 >> 0x1f < param_5) goto LAB_0081bb74;
LAB_0081bb79:
      uVar2 = param_4;
    }
    FUN_0081ba78(param_2,iVar1,uVar2);
    FUN_0081bab0(param_1,iVar1,uVar2);
    bVar3 = param_4 < uVar2;
    param_4 = param_4 - uVar2;
    param_5 = (param_5 - ((int)uVar2 >> 0x1f)) - (uint)bVar3;
  } while( true );
}

