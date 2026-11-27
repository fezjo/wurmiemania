// 0088184c FUN_0088184c size=72

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0088184c(int param_1)

{
  float fVar1;
  undefined4 uVar2;
  
  uVar2 = FUN_00860610((int *)(*(int *)(param_1 + 0x1c) + 0x18),
                       (int *)(*(int *)(param_1 + 0x1c) + 0x18));
  if (((char)uVar2 != '\0') && (*(float *)(param_1 + 0x20) == _DAT_00881894)) {
    fVar1 = *(float *)(param_1 + 0x24);
    if (((fVar1 == _DAT_00881898) != 0) &&
       ((*(char *)(param_1 + 0x28) == '\0' && (*(char *)(param_1 + 0x29) == '\0')))) {
      return CONCAT31((int3)(CONCAT22((short)((uint)uVar2 >> 0x10),
                                      (ushort)(fVar1 < _DAT_00881898) << 8 |
                                      (ushort)(NAN(fVar1) || NAN(_DAT_00881898)) << 10 |
                                      (ushort)(fVar1 == _DAT_00881898) << 0xe) >> 8),1);
    }
  }
  return 0;
}

