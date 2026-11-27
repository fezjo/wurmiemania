// 0086f16c FUN_0086f16c size=309

void FUN_0086f16c(int *param_1,char param_2,int *param_3)

{
  char cVar1;
  undefined4 uVar2;
  int *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_23c;
  undefined1 *puStackY_238;
  undefined1 *puStackY_234;
  undefined4 in_stack_fffffdd0;
  undefined4 in_stack_fffffdd4;
  undefined4 *local_214;
  byte local_210 [256];
  int local_110;
  byte local_10c [256];
  int local_c;
  undefined4 local_8;
  
  local_214 = (undefined4 *)0x0;
  local_8 = 0;
  local_c = 0;
  local_110 = 0;
  if (param_2 != '\0') {
    puStackY_234 = (undefined1 *)0x86f198;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_fffffdd0,in_stack_fffffdd4);
    param_3 = extraout_ECX;
  }
  puStackY_238 = &LAB_0086f2a1;
  uStackY_23c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_23c;
  puStackY_234 = local_10c + 0x108;
  FUN_00803b54(param_1,'\0',param_3);
  param_1[1] = (int)param_3;
  if (param_3 != (int *)0x0) {
    uVar2 = FUN_00803acc(param_1);
    cVar1 = (**(code **)(*param_3 + 0x14))(param_3,uVar2);
    if (cVar1 == '\0') {
      FUN_00803ad4(*param_1,local_10c);
      FUN_00804b98(&local_c,local_10c);
      FUN_00803ad4(*param_3,local_210);
      FUN_00804b98(&local_110,local_210);
      FUN_00804cb4(&local_8,5);
      FUN_00804914(local_8);
    }
    FUN_00819188((int *)param_3[2],(int)param_1);
    param_3[3] = *(int *)(param_3[2] + 8);
  }
  (**(code **)(*param_1 + 0x1c))(*param_1,&local_214);
  FUN_00804988(param_1 + 2,local_214);
  *in_FS_OFFSET = uStackY_23c;
  puStackY_234 = &LAB_0086f2a8;
  puStackY_238 = (undefined1 *)0x86f288;
  FUN_00804934((int *)&local_214);
  puStackY_238 = (undefined1 *)0x86f293;
  FUN_00804934(&local_110);
  puStackY_238 = (undefined1 *)0x86f2a0;
  FUN_00804958(&local_c,2);
  return;
}

