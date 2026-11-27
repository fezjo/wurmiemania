// 0082067c FUN_0082067c size=289

uint FUN_0082067c(int *param_1,undefined4 *param_2,undefined4 param_3,undefined *param_4,
                 undefined4 param_5)

{
  bool bVar1;
  undefined4 uVar2;
  int *piVar3;
  uint uVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar5;
  undefined4 unaff_EBX;
  undefined4 local_20;
  int *local_1c;
  undefined4 *local_18;
  int local_14;
  undefined1 local_d;
  undefined4 *local_c;
  int *local_8;
  
  local_14 = 0;
  local_1c = (int *)0x0;
  local_20 = 0;
  local_18 = (undefined4 *)0x0;
  local_c = param_2;
  local_8 = param_1;
  if (param_4._2_2_ != 0) {
    (*(code *)param_4)(param_5,&local_14,&local_1c,&local_18,&local_20);
  }
  uVar2 = FUN_008200e0(local_14,local_1c,local_18);
  local_d = (undefined1)uVar2;
  uVar5 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  if (local_c[1] == 0) {
    return uVar5;
  }
  if (local_c[2] == 0) {
    if (**(char **)*local_c != '\a') {
      return uVar5;
    }
    piVar3 = (int *)FUN_0081574c(local_8,local_c);
    uVar2 = FUN_00803d10(piVar3,(int)PTR_PTR_00817974);
    if ((char)uVar2 == '\0') {
      return uVar5;
    }
    uVar4 = FUN_0081574c(local_8,local_c);
    if ((*(byte *)(uVar4 + 0x24) & 4) == 0) {
      return uVar5;
    }
  }
  switch(**(undefined1 **)*local_c) {
  case 1:
  case 2:
  case 3:
  case 6:
    bVar1 = FUN_00820110();
    uVar5 = CONCAT31(extraout_var,bVar1);
    break;
  case 4:
    uVar5 = FUN_00820168();
    break;
  case 5:
  case 10:
  case 0xb:
    uVar5 = FUN_0082021c();
    break;
  case 7:
    uVar5 = FUN_00820344();
    break;
  case 8:
    uVar5 = FUN_0082056c();
    break;
  case 0xc:
    uVar5 = FUN_008205e4();
    break;
  case 0xf:
    uVar5 = FUN_00820490();
    break;
  case 0x10:
    bVar1 = FUN_008201c4();
    uVar5 = CONCAT31(extraout_var_00,bVar1);
  }
  return uVar5;
}

