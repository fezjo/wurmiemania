// 00870930 FUN_00870930 size=169

void FUN_00870930(int *param_1)

{
  code *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_14;
  undefined4 *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_24 = &LAB_008709d9;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  pcVar1 = FUN_00827ef0;
  if (FUN_00827ef0 == (code)0xff) {
    pcVar1 = (code *)*FUN_00827ef0;
  }
  local_10 = (undefined4 *)**(int **)(pcVar1 + *(int *)(pcVar1 + 0x10) + 0x16);
  local_8 = param_1;
  if ((local_10 != (undefined4 *)0x0) && (iVar3 = local_10[2], -1 < iVar3 + -1)) {
    local_c = 0;
    do {
      puVar2 = (undefined4 *)FUN_00819334(local_10,local_c);
      uVar6 = puVar2[1];
      puVar5 = &LAB_008709f0;
      uVar4 = puVar2[2];
      FUN_00804cb4(&local_14,3);
      (**(code **)(*local_8 + 0x3c))(local_8,local_14,*puVar2,uVar4,puVar5,uVar6);
      local_c = local_c + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_008709e0;
  puStack_24 = (undefined1 *)0x8709d8;
  FUN_00804934(&local_14);
  return;
}

