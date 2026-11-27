// 0083840c FUN_0083840c size=428

void FUN_0083840c(int *param_1,char param_2,undefined4 param_3)

{
  undefined4 uVar1;
  HWND hWnd;
  int *piVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  LPRECT lpRect;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int local_24 [2];
  int local_1c;
  int local_18;
  tagPOINT local_14;
  int *local_c;
  int local_8;
  
  bVar4 = 0;
  puStack_34 = (undefined1 *)(local_24 + 8);
  puStack_38 = &LAB_008385b1;
  uStack_3c = *in_FS_OFFSET;
  DAT_008c5b58 = param_1;
  *in_FS_OFFSET = &uStack_3c;
  local_c = (int *)0x0;
  DAT_008c5b60 = 0;
  local_8 = param_3;
  if (*(char *)((int)param_1 + 0x9b) == '\0') {
    puStack_34 = (undefined1 *)(local_24 + 8);
    FUN_00803d80(param_1,&local_c,param_3);
    if (DAT_008c5b58 == (int *)0x0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == (int *)0x0) {
      local_c = (int *)FUN_008376b8((int *)PTR_PTR_00835194,'\x01',(int)param_1);
      DAT_008c5b60 = 1;
    }
  }
  else {
    FUN_00803d80(param_1,&local_c,param_3);
    if (DAT_008c5b58 == (int *)0x0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == (int *)0x0) {
      local_c = FUN_008377d0((int *)PTR_PTR_008352e8,'\x01',(int)param_1);
      DAT_008c5b60 = 1;
    }
    piVar2 = (int *)local_c[0xe];
    uVar1 = FUN_00803d10(piVar2,(int)PTR_LAB_008364a4);
    if ((char)uVar1 == '\0') {
      piVar2 = (int *)local_c[0xe];
      if ((piVar2[0xc] == 0) &&
         (uVar1 = FUN_00803d10(piVar2,(int)PTR_LAB_008364a4), (char)uVar1 == '\0')) {
        GetCursorPos(&local_14);
        local_c[0x11] = local_14.x;
        local_c[0x12] = local_14.y;
      }
      else {
        FUN_00817c4c(0,0,local_24);
        FUN_00839bd4(piVar2,local_24,&local_1c);
        local_c[0x11] = local_1c;
        local_c[0x12] = local_18;
      }
      FUN_00817c4c(local_c[0x11] + *(int *)(local_c[0xe] + 0x48),
                   local_c[0x12] + *(int *)(local_c[0xe] + 0x4c),&local_1c);
      local_c[0x13] = local_1c;
      local_c[0x14] = local_18;
    }
    else {
      lpRect = (LPRECT)(local_c + 0x11);
      hWnd = (HWND)FUN_00840888(piVar2);
      GetWindowRect(hWnd,lpRect);
    }
    piVar3 = local_c + (uint)bVar4 * -2 + 0x18;
    piVar2 = local_c + (uint)bVar4 * -2 + 0x12;
    local_c[0x17] = local_c[0x11];
    *piVar3 = *piVar2;
    piVar3[(uint)bVar4 * -2 + 1] = piVar2[(uint)bVar4 * -2 + 1];
    (piVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
         (piVar2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
  }
  FUN_0083829c(local_c,param_2,local_8);
  *in_FS_OFFSET = uStack_3c;
  return;
}

