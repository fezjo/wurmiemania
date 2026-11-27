// 00803c38 FUN_00803c38 size=132

void FUN_00803c38(int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  puStack_20 = &LAB_00803cbc;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  *param_3 = 0;
  local_8 = param_2;
  piVar1 = FUN_00803ccc(*param_1,param_2);
  if (piVar1 != (int *)0x0) {
    if (piVar1[5] == 0) {
      FUN_00803c08(param_1,(undefined *)piVar1[6],(int *)&local_c);
      FUN_008062ec(param_3,local_c);
    }
    else {
      *param_3 = (int)param_1 + piVar1[5];
      if (*param_3 != 0) {
        (**(code **)(*(int *)*param_3 + 4))();
      }
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00803cc3;
  puStack_20 = (undefined1 *)0x803cbb;
  FUN_008062d4((int *)&local_c);
  return;
}

