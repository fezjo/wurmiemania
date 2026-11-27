// 008265c8 FUN_008265c8 size=85

void FUN_008265c8(int param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  _SYSTEM_INFO local_30;
  int local_c;
  int local_8;
  
  local_c = param_2;
  local_8 = param_1;
  GetSystemInfo(&local_30);
  local_c = local_c + -1;
  if (-1 < local_c) {
    if (local_30.wProcessorLevel == 3) {
      do {
        uVar2 = *(undefined4 *)(local_8 + local_c * 4);
        *(uint *)(local_8 + local_c * 4) =
             CONCAT31((int3)CONCAT31((int3)uVar2,(char)((uint)uVar2 >> 8)),
                      (char)((uint)uVar2 >> 0x10)) & 0xffffff;
        local_c = local_c + -1;
      } while (-1 < local_c);
    }
    else {
      do {
        uVar1 = *(uint *)(local_8 + local_c * 4);
        *(uint *)(local_8 + local_c * 4) =
             ((uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 | uVar1 << 0x18) >> 8;
        local_c = local_c + -1;
      } while (-1 < local_c);
    }
  }
  return;
}

