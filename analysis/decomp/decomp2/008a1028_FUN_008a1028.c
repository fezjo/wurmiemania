// 008a1028 FUN_008a1028 size=1560

void FUN_008a1028(void)

{
  uint uVar1;
  undefined4 extraout_ECX;
  uint extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar2;
  undefined1 in_OF;
  int in_stack_00000004;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  uVar3 = 4;
  uVar1 = FUN_00802b54();
  uVar1 = FUN_008057f8(uVar1,extraout_EDX,extraout_ECX,uVar3,uVar4);
  iVar2 = extraout_EDX_00;
  if ((bool)in_OF) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_EDX_01;
  }
  if ((int)uVar1 >> 0x1f != iVar2) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  switch(**(undefined1 **)(in_stack_00000004 + -4)) {
  case 0:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"cherry1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"cherry2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"cherry1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"cherry2");
      return;
    }
    break;
  case 1:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"fire1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"fire2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"fire1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"fire3");
      return;
    }
    break;
  case 2:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"bomb1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"bomb2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"bomb1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"bomb3");
      return;
    }
    break;
  case 3:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"heart1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"heart2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"heart1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"heart2");
      return;
    }
    break;
  case 4:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"poison1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"poison2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"poison1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"poison2");
      return;
    }
    break;
  case 5:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_up_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_up_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_up_1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_up_2");
      return;
    }
    break;
  case 6:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_down_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_down_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_down_1");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_down_2");
      return;
    }
    break;
  case 7:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_digger_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_digger_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_digger_3");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_digger_2");
      return;
    }
    break;
  case 8:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_xonix_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_xonix_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_xonix_3");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_xonix_4");
      return;
    }
    break;
  case 9:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_rocket_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_rocket_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_rocket_3");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_rocket_2");
      return;
    }
    break;
  case 10:
    if (uVar1 == 0) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_virus_1");
    }
    else if (uVar1 == 1) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_virus_2");
    }
    else if (uVar1 == 2) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_virus_3");
    }
    else if (uVar1 == 3) {
      FUN_0087783c(*(int *)(**(int **)(in_stack_00000004 + 8) + 0x90),(uint *)"b_no_virus_2");
    }
  }
  return;
}

