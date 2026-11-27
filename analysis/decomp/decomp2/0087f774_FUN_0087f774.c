// 0087f774 FUN_0087f774 size=1179

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0087f774(int param_1,int *param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  float fVar2;
  int iVar3;
  float *pfVar4;
  float *pfVar5;
  float10 in_ST0;
  float local_8c [5];
  float local_78;
  float local_6c;
  float local_68;
  float local_64;
  undefined4 local_60;
  float local_54;
  undefined4 local_50;
  double local_4c;
  double local_44;
  double local_3c;
  double local_34;
  double local_2c;
  double local_24;
  double local_1c;
  double local_14;
  int *local_8;
  
  if ((0 < param_3) && (0 < param_5)) {
    cVar1 = *(char *)(param_1 + 0xb8);
    local_8 = param_2;
    if (cVar1 == '\x02') {
      gluOrtho2D();
      *(undefined4 *)(param_1 + 0x98) = 0xbf800000;
      FUN_008601c4();
      *(float *)(param_1 + 0xa0) = (float)(in_ST0 / (float10)_DAT_0087fc10);
    }
    else if (cVar1 == '\x03') {
      FUN_008601c4();
      *(float *)(param_1 + 0xa0) = (float)(in_ST0 / (float10)_DAT_0087fc10);
      if (*(short *)(param_1 + 0xca) != 0) {
        (**(code **)(param_1 + 200))(*(undefined4 *)(param_1 + 0xcc),local_8,param_3);
      }
    }
    else {
      local_3c = (double)param_3;
      if (local_3c < (double)param_5) {
        local_3c = (double)param_5;
      }
      if ((cVar1 == '\0') || (cVar1 == '\x04')) {
        fVar2 = *(float *)(param_1 + 0x9c) / ((float)param_3 * *(float *)(param_1 + 0xbc));
      }
      else {
        fVar2 = (_DAT_0087fc14 * *(float *)(param_1 + 0x9c)) /
                ((float)param_3 * *(float *)(param_1 + 0x90) * *(float *)(param_1 + 0xbc));
      }
      local_1c = (double)(((float)param_3 *
                          (float)((param_2[2] * 2 + *param_2 * 2) - param_3) * fVar2) /
                         (_DAT_0087fc10 * (float)local_3c));
      local_14 = (double)(((float)param_3 * -((float)(param_3 + *param_2 * -2) * fVar2)) /
                         (_DAT_0087fc10 * (float)local_3c));
      if ((*(char *)(param_1 + 0xb8) == '\0') || (*(char *)(param_1 + 0xb8) == '\x04')) {
        fVar2 = *(float *)(param_1 + 0x9c) / ((float)param_5 * *(float *)(param_1 + 0xbc));
      }
      else {
        fVar2 = (_DAT_0087fc14 * *(float *)(param_1 + 0x9c)) /
                ((float)param_5 * *(float *)(param_1 + 0x90) * *(float *)(param_1 + 0xbc));
      }
      local_4c = (double)fVar2;
      local_24 = ((double)param_5 * (double)((param_2[3] * 2 + param_2[1] * 2) - param_5) * local_4c
                 ) / ((double)_DAT_0087fc10 * local_3c);
      local_44 = (double)(param_5 + param_2[1] * -2) * local_4c;
      local_2c = ((double)param_5 * -local_44) / ((double)_DAT_0087fc10 * local_3c);
      *(float *)(param_1 + 0x98) =
           (float)((((float10)param_4 * (float10)*(float *)(param_1 + 0x90) * (float10)_DAT_0087fc10
                    ) / (_DAT_0087fc18 * (float10)local_3c)) * (float10)*(float *)(param_1 + 0x9c));
      local_34 = (double)(*(float *)(param_1 + 0x98) + *(float *)(param_1 + 0x94));
      cVar1 = *(char *)(param_1 + 0xb8);
      if (cVar1 == '\0') {
        glFrustum();
      }
      else if (cVar1 == '\x01') {
        glOrtho();
      }
      else if (cVar1 == '\x04') {
        pfVar4 = (float *)PTR_DAT_008c3f8c;
        pfVar5 = local_8c;
        for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
          *pfVar5 = *pfVar4;
          pfVar4 = pfVar4 + 1;
          pfVar5 = pfVar5 + 1;
        }
        local_8c[0] = (float)(((float10)_DAT_0087fc10 * (float10)*(float *)(param_1 + 0x98)) /
                             ((float10)local_1c - (float10)local_14));
        local_78 = (float)(((float10)_DAT_0087fc10 * (float10)*(float *)(param_1 + 0x98)) /
                          ((float10)local_24 - (float10)local_2c));
        local_6c = (float)(((float10)local_1c + (float10)local_14) /
                          ((float10)local_1c - (float10)local_14));
        local_68 = (float)(((float10)local_24 + (float10)local_2c) /
                          ((float10)local_24 - (float10)local_2c));
        local_64 = _DAT_008c38d4 - _DAT_0087fc24;
        local_60 = 0xbf800000;
        local_54 = (_DAT_008c38d4 - _DAT_0087fc10) * *(float *)(param_1 + 0x98);
        local_50 = 0;
        glMultMatrixf();
      }
      else {
        FUN_00804914("Assertion failure");
      }
      FUN_008601c4();
      *(float *)(param_1 + 0xa0) = (float)(in_ST0 / (float10)*(float *)(param_1 + 0x98));
    }
  }
  return;
}

