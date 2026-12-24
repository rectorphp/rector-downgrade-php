<?php

namespace Rector\Tests\DowngradePhp80\Rector\New_\DowngradeArbitraryExpressionsSupportRector\Fixture;

class NewInsideClosure
{
    public function run()
    {
        $factory = function ($item) {
            $object = new ($item->className());
            return $object;
        };

        return $factory;
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\New_\DowngradeArbitraryExpressionsSupportRector\Fixture;

class NewInsideClosure
{
    public function run()
    {
        $factory = function ($item) {
            $className = $item->className();
            $object = new $className();
            return $object;
        };

        return $factory;
    }
}

?>
