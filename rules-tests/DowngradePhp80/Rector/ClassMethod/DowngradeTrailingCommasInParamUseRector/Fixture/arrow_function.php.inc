<?php

namespace Rector\Tests\DowngradePhp80\Rector\ClassMethod\DowngradeTrailingCommasInParamUseRector\Fixture;

class ArrowFunction
{
    public function run()
    {
        return fn ($a, $b,) => $a + $b;
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\ClassMethod\DowngradeTrailingCommasInParamUseRector\Fixture;

class ArrowFunction
{
    public function run()
    {
        return fn ($a, $b) => $a + $b;
    }
}

?>
