// 0081b6ec FUN_0081b6ec size=148

void FUN_0081b6ec(int param_1,uint param_2,uint param_3,undefined *param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint local_14;
  uint local_c;
  
  local_c = param_2;
  do {
    local_14 = local_c + param_3 >> 1;
    uVar2 = local_c;
    uVar3 = param_3;
    do {
      while (iVar1 = (*(code *)param_4)(param_1,uVar2,local_14), iVar1 < 0) {
        uVar2 = uVar2 + 1;
      }
      while (iVar1 = (*(code *)param_4)(param_1,uVar3,local_14), 0 < iVar1) {
        uVar3 = uVar3 - 1;
      }
      if ((int)uVar2 <= (int)uVar3) {
        FUN_0081b404(param_1,uVar2,uVar3);
        if (uVar2 == local_14) {
          local_14 = uVar3;
        }
        else if (uVar3 == local_14) {
          local_14 = uVar2;
        }
        uVar2 = uVar2 + 1;
        uVar3 = uVar3 - 1;
      }
    } while ((int)uVar2 <= (int)uVar3);
    if ((int)local_c < (int)uVar3) {
      FUN_0081b6ec(param_1,local_c,uVar3,param_4);
    }
    local_c = uVar2;
  } while ((int)uVar2 < (int)param_3);
  return;
}

