<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class CoalesceInArrayKeepOther
{
    public function run($a, $b)
    {
        $items = [$a ?? 'default', $b ?? throw new \RuntimeException()];
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class CoalesceInArrayKeepOther
{
    public function run($a, $b)
    {
        if ($b === null) {
            throw new \RuntimeException();
        }
        $items = [$a ?? 'default', $b];
    }
}

?>
