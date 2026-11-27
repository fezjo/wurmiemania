// 0088250c FUN_0088250c size=310

void FUN_0088250c(int param_1,int *param_2,int param_3,int *param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  byte bVar6;
  int aiStackY_1808 [1519];
  undefined4 local_2c;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  bVar6 = 0;
  local_c = param_3;
  local_8 = param_2;
  glMatrixMode();
  glLoadIdentity();
  if (param_4 != (int *)0x0) {
    uVar2 = param_4[3] - param_4[1] >> 0x1f;
    local_10 = (param_4[3] - param_4[1] ^ uVar2) - uVar2;
    uVar2 = param_4[2] - *param_4;
    uVar3 = (int)uVar2 >> 0x1f;
    local_14 = (uVar2 ^ uVar3) - uVar3;
    local_18 = param_4[1] + param_4[3] >> 1;
    if (local_18 < 0) {
      local_18 = local_18 + (uint)((param_4[1] + param_4[3] & 1U) != 0);
    }
    local_18 = *(int *)(param_1 + 0x108) - local_18;
    uVar2 = *param_4 + param_4[2];
    local_1c = (int)uVar2 >> 1;
    if (local_1c < 0) {
      local_1c = local_1c + (uint)((uVar2 & 1) != 0);
    }
    gluPickMatrix();
  }
  glGetFloatv();
  if (*(int *)(param_1 + 0x130) != 0) {
    FUN_0087f774(*(int *)(param_1 + 0x130),local_8,*(int *)(param_1 + 0x104),local_c,
                 *(int *)(param_1 + 0x108));
    glGetFloatv();
  }
  glMatrixMode();
  glLoadIdentity();
  iVar1 = *(int *)(param_1 + 0x130);
  if (iVar1 != 0) {
    *(int *)(*(int *)(iVar1 + 0x5c) + 0x48) = iVar1;
    FUN_0087f5d0(iVar1);
    FUN_0087d3d4(*(int *)(param_1 + 0x130),&stack0xffffffd4);
    piVar4 = (int *)(param_1 + 0xf0 + (uint)bVar6 * -8);
    *(undefined4 *)(param_1 + 0xec) = local_2c;
    piVar5 = piVar4 + (uint)bVar6 * -2 + 1;
    *piVar4 = aiStackY_1808[(uint)bVar6 * -2 + 0x5f8];
    *piVar5 = aiStackY_1808[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x5f9];
    piVar5[(uint)bVar6 * -2 + 1] =
         (aiStackY_1808 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x5f9)[(uint)bVar6 * -2 + 1];
  }
  glGetFloatv();
  return;
}

