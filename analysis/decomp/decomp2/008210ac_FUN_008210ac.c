// 008210ac FUN_008210ac size=264

void FUN_008210ac(int param_1,int *param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 *extraout_ECX;
  undefined4 *puVar4;
  
  if (param_3[1] == 0) {
    return;
  }
  puVar4 = param_3;
  if (param_3[2] == 0) {
    if (**(char **)*param_3 != '\a') {
      return;
    }
    piVar1 = (int *)FUN_0081574c(param_2,param_3);
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00817974);
    if ((char)uVar2 == '\0') {
      return;
    }
    uVar3 = FUN_0081574c(param_2,param_3);
    puVar4 = extraout_ECX;
    if ((*(byte *)(uVar3 + 0x24) & 4) == 0) {
      return;
    }
  }
  uVar3 = FUN_0082067c(param_2,param_3,puVar4,&LAB_00821854,param_1);
  if ((char)uVar3 == '\0') {
    FUN_008200e0(*(int *)(param_1 + 0x20),*(int **)(param_1 + 0x18),*(undefined4 **)(param_1 + 0x28)
                );
    switch(**(undefined1 **)*param_3) {
    case 1:
    case 2:
    case 3:
    case 6:
      FUN_008209dc();
      break;
    case 4:
      FUN_00820a9c();
      break;
    case 5:
    case 10:
    case 0xb:
      FUN_00820b18();
      break;
    case 7:
      FUN_00820cb8();
      break;
    case 8:
      FUN_00820fa0();
      break;
    case 0xc:
      FUN_00821048();
      break;
    case 0xf:
      FUN_00820ec4();
      break;
    case 0x10:
      FUN_00820adc();
    }
  }
  return;
}

