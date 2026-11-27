// 008780f4 FUN_008780f4 size=167

void FUN_008780f4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0087819b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008738fc);
  if ((char)uVar1 == '\0') {
    FUN_0081995c(param_1,param_2);
  }
  else {
    FUN_00878b64(param_1[1],(undefined4 *)param_2[4],&local_8);
    FUN_00804988(param_1 + 4,local_8);
    iVar2 = FUN_00878788(*param_1,param_1[4]);
    param_1[5] = iVar2;
    (**(code **)(*(int *)param_1[6] + 8))((int *)param_1[6],param_2[6]);
    (**(code **)(*(int *)param_1[7] + 8))((int *)param_1[7],param_2[7]);
    (**(code **)(*(int *)param_1[8] + 8))((int *)param_1[8],param_2[8]);
    FUN_00804988(param_1 + 0x1a,(undefined4 *)param_2[0x1a]);
    FUN_00878914((int)param_1);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008781a2;
  puStack_1c = (undefined1 *)0x87819a;
  FUN_00804934(&local_8);
  return;
}

