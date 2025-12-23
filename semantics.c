/* * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdlib.h>
#include <string.h>
#include "semantics.h"
#include "error.h"

extern SymTab* symtab;
extern Token* currentToken;

// Tìm kiếm đối tượng trong các phạm vi từ hiện tại ra ngoài, và cuối cùng là toàn cục
Object* lookupObject(char *name) {
  Scope* scope = symtab->currentScope;
  Object* obj;

  // 1. Tìm trong phạm vi hiện tại và các phạm vi bao ngoài (outer scopes)
  while (scope != NULL) {
    obj = findObject(scope->objList, name);
    if (obj != NULL) return obj;
    scope = scope->outer;
  }
  
  // 2. Nếu không thấy, tìm trong danh sách đối tượng toàn cục (Global Object List - nơi chứa READ, WRITE...)
  obj = findObject(symtab->globalObjectList, name);
  if (obj != NULL) return obj;

  return NULL;
}

// Kiểm tra xem tên định danh có bị trùng trong phạm vi hiện tại không (dùng khi khai báo mới)
void checkFreshIdent(char *name) {
  Object* obj = findObject(symtab->currentScope->objList, name);
  if (obj != NULL) {
    error(ERR_DUPLICATE_IDENT, currentToken->lineNo, currentToken->colNo);
  }
}

// Kiểm tra một định danh bất kỳ đã được khai báo chưa
Object* checkDeclaredIdent(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_IDENT, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra hằng số
Object* checkDeclaredConstant(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_CONSTANT, currentToken->lineNo, currentToken->colNo);
  }
  if (obj->kind != OBJ_CONSTANT) {
    error(ERR_INVALID_CONSTANT, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra kiểu dữ liệu
Object* checkDeclaredType(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_TYPE, currentToken->lineNo, currentToken->colNo);
  }
  if (obj->kind != OBJ_TYPE) {
    error(ERR_INVALID_TYPE, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra biến (bao gồm cả biến thường và tham số hàm)
Object* checkDeclaredVariable(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_VARIABLE, currentToken->lineNo, currentToken->colNo);
  }
  // Trong Pascal/KPL, tham số cũng được coi là biến khi sử dụng
  if (obj->kind != OBJ_VARIABLE && obj->kind != OBJ_PARAMETER) {
    error(ERR_INVALID_VARIABLE, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra hàm
Object* checkDeclaredFunction(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_FUNCTION, currentToken->lineNo, currentToken->colNo);
  }
  if (obj->kind != OBJ_FUNCTION) {
    error(ERR_INVALID_FUNCTION, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra thủ tục
Object* checkDeclaredProcedure(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_PROCEDURE, currentToken->lineNo, currentToken->colNo);
  }
  if (obj->kind != OBJ_PROCEDURE) {
    error(ERR_INVALID_PROCEDURE, currentToken->lineNo, currentToken->colNo);
  }
  return obj;
}

// Kiểm tra định danh ở vế trái phép gán (LValue)
// LValue hợp lệ: Biến, Tham số, hoặc Tên hàm (để gán giá trị trả về cho hàm)
Object* checkDeclaredLValueIdent(char* name) {
  Object* obj = lookupObject(name);
  if (obj == NULL) {
    error(ERR_UNDECLARED_IDENT, currentToken->lineNo, currentToken->colNo);
  }

  switch (obj->kind) {
    case OBJ_VARIABLE:
    case OBJ_PARAMETER:
      break;
    case OBJ_FUNCTION:
      // Nếu gán cho tên hàm, thì phải đang ở trong scope của chính hàm đó
      // (ví dụ: Function F... Begin F := 10; End)
      if (obj != symtab->currentScope->owner) {
        error(ERR_INVALID_IDENT, currentToken->lineNo, currentToken->colNo);
      }
      break;
    default:
      error(ERR_INVALID_IDENT, currentToken->lineNo, currentToken->colNo);
  }

  return obj;
}