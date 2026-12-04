<?php

namespace Rector\Tests\DowngradePhp74\Rector\ArrowFunction\ArrowFunctionToAnonymousFunctionRector\Fixture;

final class AssignVariableOnRightSide
{
    public function run($value)
    {
        $callable = fn () => $result = $value;
        $withParam = fn ($value) => $result = $value;
        $nested = fn () => fn () => $result = $value;
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp74\Rector\ArrowFunction\ArrowFunctionToAnonymousFunctionRector\Fixture;

final class AssignVariableOnRightSide
{
    public function run($value)
    {
        $callable = function () use ($value) {
            return $result = $value;
        };
        $withParam = function ($value) {
            return $result = $value;
        };
        $nested = function () use ($value) {
            return function () use ($value) {
                return $result = $value;
            };
        };
    }
}

?>
