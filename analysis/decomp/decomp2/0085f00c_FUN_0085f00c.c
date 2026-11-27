// 0085f00c FUN_0085f00c size=662

void FUN_0085f00c(int param_1)

{
  byte bVar1;
  HWND pHVar2;
  HWND pHVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  joyinfoex_tag local_48;
  undefined4 local_14;
  undefined1 auStack_10 [4];
  
  bVar6 = 0;
  FUN_0080315c((undefined4 *)(param_1 + 0x2040),0x110,0);
  *(undefined4 *)(param_1 + 0x2038) = DAT_0085f2a4;
  *(undefined1 *)(param_1 + 0x203c) = DAT_0085f2a8;
  if (*(char *)(param_1 + 0x2037) != '\0') {
    if (*(char *)(*(int *)(param_1 + 0x202c) + 0x30) != '\0') {
      pHVar2 = (HWND)FUN_00840888(*(int **)(*(int *)(param_1 + 0x202c) + 0x3c));
      pHVar3 = GetForegroundWindow();
      if (pHVar2 != pHVar3) {
        return;
      }
    }
    if (*(int *)(param_1 + 0x2024) == 0) {
      if (*(UINT *)(param_1 + 0x216c) != 0xffffffff) {
        local_48.dwSize = 0x34;
        local_48.dwFlags = 0x4c7;
        joyGetPosEx(*(UINT *)(param_1 + 0x216c),&local_48);
        iVar5 = FUN_0085efa0(local_48.dwXpos,*(int *)(param_1 + 0x2198),*(int *)(param_1 + 0x2194),
                             *(int *)(param_1 + 0x2744),*(int *)(param_1 + 0x2304));
        *(int *)(param_1 + 0x2040) = iVar5;
        iVar5 = FUN_0085efa0(local_48.dwYpos,*(int *)(param_1 + 0x21a0),*(int *)(param_1 + 0x219c),
                             *(int *)(param_1 + 0x2754),*(int *)(param_1 + 0x2314));
        *(int *)(param_1 + 0x2044) = iVar5;
        iVar5 = FUN_0085efa0(local_48.dwZpos,*(int *)(param_1 + 0x21a8),*(int *)(param_1 + 0x21a4),
                             *(int *)(param_1 + 0x2764),*(int *)(param_1 + 0x2324));
        *(int *)(param_1 + 0x2048) = iVar5;
        *(DWORD *)(param_1 + 0x2060) = local_48.dwPOV;
        iVar5 = *(int *)(param_1 + 0x21ac);
        if (-1 < iVar5 + -1) {
          iVar4 = 0;
          do {
            if ((1 << ((byte)iVar4 & 0x1f) & local_48.dwButtons) != 0) {
              *(undefined1 *)(param_1 + 0x2070 + iVar4) = 0x80;
            }
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
      }
    }
    else {
      (**(code **)(**(int **)(param_1 + 0x2028) + 100))();
      FUN_0085dacc(param_1,0x110,(undefined4 *)(param_1 + 0x2040));
    }
    iVar5 = 0;
    do {
      if ((*(byte *)(param_1 + 0x2070 + iVar5) & 0x80) != 0) {
        local_14 = *(undefined4 *)(param_1 + 0x2038);
        auStack_10[(uint)bVar6 * -8] = *(undefined1 *)(param_1 + 0x203c + (uint)bVar6 * -8);
        bVar1 = (char)iVar5 + 4;
        if (bVar1 < 0x28) {
          auStack_10[((int)(bVar1 & 0x7f) >> 3) + -4] =
               auStack_10[((int)(bVar1 & 0x7f) >> 3) + -4] | '\x01' << (bVar1 & 7);
        }
        *(undefined4 *)(param_1 + 0x2038) = local_14;
        *(undefined1 *)(param_1 + 0x203c) = auStack_10[0];
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 != 0x20);
    if (*(int *)(param_1 + 0x2040) < 0) {
      local_14 = *(undefined4 *)(param_1 + 0x2038);
      auStack_10[(uint)bVar6 * -8] = *(undefined1 *)(param_1 + 0x203c + (uint)bVar6 * -8);
      FUN_008036bc((byte *)&local_14,&DAT_0085f2ac,'\x05');
      *(undefined4 *)(param_1 + 0x2038) = local_14;
      *(undefined1 *)(param_1 + 0x203c) = auStack_10[0];
    }
    if (0 < *(int *)(param_1 + 0x2040)) {
      local_14 = *(undefined4 *)(param_1 + 0x2038);
      auStack_10[(uint)bVar6 * -8] = *(undefined1 *)(param_1 + 0x203c + (uint)bVar6 * -8);
      FUN_008036bc((byte *)&local_14,&DAT_0085f2b4,'\x05');
      *(undefined4 *)(param_1 + 0x2038) = local_14;
      *(undefined1 *)(param_1 + 0x203c) = auStack_10[0];
    }
    if (*(int *)(param_1 + 0x2044) < 0) {
      local_14 = *(undefined4 *)(param_1 + 0x2038);
      auStack_10[(uint)bVar6 * -8] = *(undefined1 *)(param_1 + 0x203c + (uint)bVar6 * -8);
      FUN_008036bc((byte *)&local_14,&DAT_0085f2bc,'\x05');
      *(undefined4 *)(param_1 + 0x2038) = local_14;
      *(undefined1 *)(param_1 + 0x203c) = auStack_10[0];
    }
    if (0 < *(int *)(param_1 + 0x2044)) {
      local_14 = *(undefined4 *)(param_1 + 0x2038);
      auStack_10[(uint)bVar6 * -8] = *(undefined1 *)(param_1 + 0x203c + (uint)bVar6 * -8);
      FUN_008036bc((byte *)&local_14,&LAB_0085f2c4,'\x05');
      *(undefined4 *)(param_1 + 0x2038) = local_14;
      *(undefined1 *)(param_1 + 0x203c) = auStack_10[0];
    }
  }
  return;
}

