// 00825648 FUN_00825648 size=215

undefined4 FUN_00825648(int param_1)

{
  byte bVar1;
  int *piVar2;
  HBRUSH pHVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  LOGBRUSH local_14;
  undefined4 local_8;
  
  local_8 = *(int *)(param_1 + 0x10);
  if (*(int *)(local_8 + 8) != 0) {
    return *(undefined4 *)(local_8 + 8);
  }
  puStack_18 = (undefined1 *)0x82566b;
  FUN_008241a0(DAT_008c58e0);
  puStack_1c = &LAB_00825715;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (*(int *)(local_8 + 8) == 0) {
    piVar2 = *(int **)(local_8 + 0x18);
    if (piVar2 == (int *)0x0) {
      local_14.lbHatch = 0;
      bVar1 = *(byte *)(local_8 + 0x1c);
      if (bVar1 == 0) {
        local_14.lbStyle = 0;
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      }
      else if (bVar1 == 1) {
        local_14.lbStyle = 1;
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      }
      else {
        local_14.lbStyle = 2;
        local_14.lbHatch = (bVar1 & 0x7f) - 2;
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      }
    }
    else {
      local_14.lbStyle = 3;
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*piVar2 + 0x6c))(piVar2,1);
      local_14.lbHatch = (**(code **)(**(int **)(local_8 + 0x18) + 100))();
    }
    local_14.lbColor = FUN_00824988(*(uint *)(local_8 + 0x14));
    pHVar3 = CreateBrushIndirect(&local_14);
    *(HBRUSH *)(local_8 + 8) = pHVar3;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x82571c;
  puStack_1c = (undefined1 *)0x825714;
  uVar4 = FUN_008241ac(DAT_008c58e0);
  return uVar4;
}

