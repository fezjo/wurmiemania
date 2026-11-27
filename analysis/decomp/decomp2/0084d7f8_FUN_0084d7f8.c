// 0084d7f8 FUN_0084d7f8 size=376

void FUN_0084d7f8(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  UINT UVar3;
  undefined4 uVar4;
  UINT UVar5;
  int local_1c;
  UINT local_18;
  UINT local_14;
  UINT local_10;
  undefined1 local_c [8];
  
  *(undefined4 *)(param_2 + 0xc) = 0;
  local_10 = 0xffffffff;
  local_14 = 0xffffffff;
  local_18 = 0xffffffff;
  iVar2 = GetMenuItemCount(*(HMENU *)(param_2 + 8));
  if (-1 < iVar2 + -1) {
    UVar5 = 0;
    local_1c = iVar2;
    do {
      UVar3 = GetMenuState(*(HMENU *)(param_2 + 8),UVar5,0x400);
      uVar4 = FUN_0084d6b4(*(HMENU *)(param_2 + 8),UVar3,UVar5,*(byte *)(param_2 + 4),
                           (int)(local_c + 8));
      if ((char)uVar4 != '\0') {
        if ((UVar3 & 2) == 0) {
          if ((int)local_10 < 0) {
            *(undefined4 *)(param_2 + 0xc) = 2;
            local_10 = UVar5;
          }
          else {
            *(undefined4 *)(param_2 + 0xc) = 3;
          }
          if ((UVar3 & 0x80) == 0) {
            if (-1 < (int)local_14) {
              local_18 = UVar5;
            }
          }
          else {
            local_14 = UVar5;
          }
        }
        else if ((int)local_10 < 0) {
          local_10 = 0xfffffffe;
        }
      }
      UVar5 = UVar5 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  if ((int)local_10 < -1) {
    *(undefined4 *)(param_2 + 0xc) = 0x10000;
  }
  else {
    if (((int)local_10 < 0) && (-1 < iVar2 + -1)) {
      UVar5 = 0;
      local_1c = iVar2;
      do {
        UVar3 = GetMenuState(*(HMENU *)(param_2 + 8),UVar5,0x400);
        cVar1 = FUN_0084d710(*(HMENU *)(param_2 + 8),(ushort)UVar3,UVar5,
                             *(undefined1 *)(param_2 + 4),(int)(local_c + 8));
        if (cVar1 != '\0') {
          if ((UVar3 & 2) != 0) {
            *(undefined4 *)(param_2 + 0xc) = 0x10000;
            return;
          }
          if ((int)local_10 < 0) {
            *(undefined4 *)(param_2 + 0xc) = 2;
            local_10 = UVar5;
          }
          else {
            *(undefined4 *)(param_2 + 0xc) = 3;
          }
          if ((UVar3 & 0x80) == 0) {
            if (-1 < (int)local_14) {
              local_18 = UVar5;
            }
          }
          else {
            local_14 = UVar5;
          }
        }
        UVar5 = UVar5 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    if (*(int *)(param_2 + 0xc) == 2) {
      *(UINT *)(param_2 + 0xc) = local_10 | 0x20000;
    }
    else if (*(int *)(param_2 + 0xc) == 3) {
      if ((int)local_18 < 0) {
        local_18 = local_10;
      }
      *(UINT *)(param_2 + 0xc) = local_18 | 0x30000;
    }
  }
  return;
}

