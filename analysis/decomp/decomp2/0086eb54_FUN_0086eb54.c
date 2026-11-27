// 0086eb54 FUN_0086eb54 size=104

void FUN_0086eb54(int param_1,int param_2,int param_3)

{
  if (param_2 == 0x404) {
    if (param_3 != *(int *)(param_1 + 0xb0)) {
      *(int *)(param_1 + 0xb0) = param_3;
      glPolygonMode();
      return;
    }
  }
  else if (param_2 == 0x405) {
    if (param_3 != *(int *)(param_1 + 0xb4)) {
      *(int *)(param_1 + 0xb4) = param_3;
      glPolygonMode();
      return;
    }
  }
  else if ((param_2 == 0x408) &&
          ((param_3 != *(int *)(param_1 + 0xb0) || (param_3 != *(int *)(param_1 + 0xb4))))) {
    *(int *)(param_1 + 0xb0) = param_3;
    *(int *)(param_1 + 0xb4) = param_3;
    glPolygonMode();
  }
  return;
}

