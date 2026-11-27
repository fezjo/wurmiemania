// 00802cb0 FUN_00802cb0 size=427

DWORD FUN_00802cb0(undefined4 *param_1)

{
  DWORD DVar1;
  HANDLE pvVar2;
  LONG lDistanceToMove;
  BOOL BVar3;
  uint uVar4;
  DWORD dwCreationDisposition;
  DWORD aDStackY_220 [128];
  uint uVar5;
  
  param_1[3] = 0;
  param_1[4] = 0;
  uVar5 = (uint)*(ushort *)(param_1 + 1);
  if (uVar5 == 0xd7b1) {
    DVar1 = 0x80000000;
    dwCreationDisposition = 3;
    param_1[7] = &LAB_00802c04;
  }
  else {
    if (uVar5 == 0xd7b2) {
      DVar1 = 0x40000000;
      dwCreationDisposition = 2;
    }
    else {
      if (uVar5 - 0xd7b3 != 0) {
        return uVar5 - 0xd7b3;
      }
      DVar1 = 0xc0000000;
      dwCreationDisposition = 3;
    }
    param_1[7] = &LAB_00802c44;
  }
  param_1[9] = FUN_00802c90;
  param_1[8] = &LAB_00802c40;
  if (*(char *)(param_1 + 0x12) == '\0') {
    param_1[2] = 0x80;
    param_1[9] = &LAB_00802c40;
    param_1[5] = param_1 + 0x53;
    if (*(short *)(param_1 + 1) == -0x284e) {
      if (param_1 == (undefined4 *)&DAT_008c53e4) {
        DVar1 = 0xfffffff4;
      }
      else {
        DVar1 = 0xfffffff5;
      }
    }
    else {
      DVar1 = 0xfffffff6;
    }
    pvVar2 = GetStdHandle(DVar1);
    if (pvVar2 != (HANDLE)0xffffffff) {
      *param_1 = pvVar2;
LAB_00802e17:
      if (*(short *)(param_1 + 1) != -0x284f) {
        DVar1 = GetFileType((HANDLE)*param_1);
        if (DVar1 == 0) {
          CloseHandle((HANDLE)*param_1);
          *(undefined2 *)(param_1 + 1) = 0xd7b0;
          return 0x69;
        }
        if (DVar1 == 2) {
          param_1[8] = &LAB_00802c44;
        }
      }
      return 0;
    }
  }
  else {
    pvVar2 = CreateFileA((LPCSTR)(param_1 + 0x12),DVar1,1,(LPSECURITY_ATTRIBUTES)0x0,
                         dwCreationDisposition,0x80,(HANDLE)0x0);
    if (pvVar2 != (HANDLE)0xffffffff) {
      *param_1 = pvVar2;
      if (*(short *)(param_1 + 1) != -0x284d) goto LAB_00802e17;
      *(short *)(param_1 + 1) = *(short *)(param_1 + 1) + -1;
      DVar1 = GetFileSize((HANDLE)*param_1,(LPDWORD)0x0);
      if (DVar1 != 0xffffffff) {
        lDistanceToMove = DVar1 - 0x80;
        if (DVar1 + 1 < 0x81) {
          lDistanceToMove = 0;
        }
        DVar1 = SetFilePointer((HANDLE)*param_1,lDistanceToMove,(PLONG)0x0,0);
        if (DVar1 != 0xffffffff) {
          uVar5 = 0;
          BVar3 = ReadFile((HANDLE)*param_1,param_1 + 0x53,0x80,aDStackY_220 + 0x86,
                           (LPOVERLAPPED)0x0);
          if (BVar3 == 1) {
            for (uVar4 = 0; uVar4 < uVar5; uVar4 = uVar4 + 1) {
              if (*(char *)((int)param_1 + uVar4 + 0x14c) == '\x0e') {
                DVar1 = SetFilePointer((HANDLE)*param_1,uVar4 - uVar5,(PLONG)0x0,2);
                if ((DVar1 == 0xffffffff) || (BVar3 = SetEndOfFile((HANDLE)*param_1), BVar3 != 1))
                goto LAB_00802e4e;
                break;
              }
            }
            goto LAB_00802e17;
          }
        }
      }
    }
  }
LAB_00802e4e:
  *(undefined2 *)(param_1 + 1) = 0xd7b0;
  DVar1 = GetLastError();
  return DVar1;
}

