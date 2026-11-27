// 008b2360 FUN_008b2360 size=54

void FUN_008b2360(int param_1)

{
  int *piVar1;
  uint uVar2;
  uint local_c;
  
  local_c = 0;
  do {
    uVar2 = local_c;
    if (0x1f < local_c) {
      uVar2 = thunk_FUN_00802898(local_c);
    }
    piVar1 = *(int **)(param_1 + 4 + uVar2 * 4);
    (**(code **)(*piVar1 + 0x3c))(piVar1,1);
    local_c = local_c + 1;
  } while (local_c != 0x20);
  return;
}

