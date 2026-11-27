// 0087f5d0 FUN_0087f5d0 size=419

void FUN_0087f5d0(int param_1)

{
  float *pfVar1;
  float *pfVar2;
  byte bVar3;
  float afStack_1858 [1539];
  float local_4c [16];
  
  bVar3 = 0;
  if (*(short *)(param_1 + 0xc2) == 0) {
    if (*(int *)(param_1 + 0xa4) == 0) {
      FUN_0087d230(*(int *)(param_1 + 0x58),local_4c);
      FUN_0087d3d4(param_1,afStack_1858 + 0x5ff);
      FUN_00860d1c((float *)(*(int *)(param_1 + 0x48) + 0x18),local_4c,afStack_1858 + 0x5f7);
      pfVar1 = (float *)(param_1 + 0xac + (uint)bVar3 * -8);
      *(float *)(param_1 + 0xa8) = afStack_1858[0x5f7];
      pfVar2 = pfVar1 + (uint)bVar3 * -2 + 1;
      *pfVar1 = afStack_1858[(uint)bVar3 * -2 + 0x5f8];
      *pfVar2 = afStack_1858[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5f9];
      pfVar2[(uint)bVar3 * -2 + 1] =
           (afStack_1858 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5f9)[(uint)bVar3 * -2 + 1];
      FUN_00860d1c((float *)(*(int *)(param_1 + 0x4c) + 0x18),local_4c,afStack_1858 + 0x5fb);
      gluLookAt();
    }
    else {
      FUN_0087d3d4(*(int *)(param_1 + 0xa4),afStack_1858 + 0x5f7);
      FUN_0087d3d4(param_1,afStack_1858 + 0x5ff);
      FUN_0085fc14(afStack_1858 + 0x5f7,afStack_1858 + 0x5ff,afStack_1858 + 0x5fb);
      FUN_008603ac(afStack_1858 + 0x5fb);
      pfVar1 = (float *)(param_1 + 0xac + (uint)bVar3 * -8);
      *(float *)(param_1 + 0xa8) = afStack_1858[0x5fb];
      pfVar2 = pfVar1 + (uint)bVar3 * -2 + 1;
      *pfVar1 = afStack_1858[(uint)bVar3 * -2 + 0x5fc];
      *pfVar2 = afStack_1858[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5fd];
      pfVar2[(uint)bVar3 * -2 + 1] =
           (afStack_1858 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 0x5fd)[(uint)bVar3 * -2 + 1];
      gluLookAt();
    }
    FUN_0087dfb4(param_1);
  }
  else {
    (**(code **)(param_1 + 0xc0))(*(undefined4 *)(param_1 + 0xc4),param_1);
  }
  return;
}

