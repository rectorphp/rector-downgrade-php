<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class TwoThrowCoalesces
{
    public function run($a, $b)
    {
        $items = [$a ?? throw new \LogicException(), $b ?? throw new \RuntimeException()];
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class TwoThrowCoalesces
{
    public function run($a, $b)
    {
        if ($a === null) {
            throw new \LogicException();
        }
        if ($b === null) {
            throw new \RuntimeException();
        }
        $items = [$a, $b];
    }
}

?>
