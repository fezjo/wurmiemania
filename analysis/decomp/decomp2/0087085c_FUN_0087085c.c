// 0087085c FUN_0087085c size=190

void FUN_0087085c(char *param_1)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_2c;
  undefined1 *puStackY_28;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_1c = &LAB_00870921;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_8 = 0;
  if (param_1 == (char *)0x0) {
    *in_FS_OFFSET = uStack_20;
    puStack_18 = &LAB_00870928;
    puStack_1c = (undefined1 *)0x870920;
    FUN_00804934(&local_10);
    return;
  }
  if (*param_1 == '.') {
    puStackY_28 = (undefined1 *)0x87089f;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00804e54((int)param_1,2,0x7fffffff,&local_10);
    uVar2 = extraout_ECX;
  }
  else {
    FUN_008049cc(&local_10,(int)param_1);
    uVar2 = extraout_ECX_00;
  }
  local_c = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',uVar2);
  puStackY_28 = &LAB_00870904;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  FUN_00870930(local_c);
  iVar1 = (**(code **)(*local_c + 0x58))(local_c,local_10);
  if (-1 < iVar1) {
    local_8 = (**(code **)(*local_c + 0x18))(local_c,iVar1);
  }
  *in_FS_OFFSET = uStackY_2c;
  puStackY_28 = (undefined1 *)0x870903;
  FUN_00803b84(local_c);
  return;
}

