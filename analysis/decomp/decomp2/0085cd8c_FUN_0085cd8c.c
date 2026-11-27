// 0085cd8c FUN_0085cd8c size=139

void FUN_0085cd8c(int param_1,int *param_2)

{
  undefined4 uVar1;
  int local_14;
  int local_10;
  
  local_14 = *param_2;
  local_10 = param_2[1];
  if (local_14 < -10000) {
    local_14 = -10000;
  }
  if (10000 < local_14) {
    local_14 = 10000;
  }
  if (local_10 < -10000) {
    local_10 = -10000;
  }
  if (10000 < local_10) {
    local_10 = 10000;
  }
  uVar1 = FUN_00808960((int *)(param_1 + 0x18),&local_14,8);
  if ((char)uVar1 == '\0') {
    *(int *)(param_1 + 0x18) = local_14;
    *(int *)(param_1 + 0x1c) = local_10;
    uVar1 = FUN_0085c874(param_1);
    if ((char)uVar1 != '\0') {
      FUN_0085cc44(param_1);
    }
  }
  return;
}

