<?php

declare(strict_types=1);

namespace Rector\NodeFactory;

use PhpParser\Node\Expr\Ternary;
use PhpParser\Node\Expr\Variable;
use PhpParser\Node\Stmt\Expression;
use PhpParser\Node\Stmt\Return_;
use Rector\DowngradePhp\Naming\VariableNaming;
use Rector\NodeTypeResolver\Node\AttributeKey;

final readonly class NamedVariableFactory
{
    public function __construct(
        private VariableNaming $variableNaming,
    ) {
    }

    public function createVariable(string $variableName, Expression|Return_|Ternary $expression): Variable
    {
        $scope = $expression->getAttribute(AttributeKey::SCOPE);

        $variableName = $this->variableNaming->createCountedValueName($variableName, $scope);
        return new Variable($variableName);
    }
}
